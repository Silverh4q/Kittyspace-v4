#include "SectionHelper.h"

namespace Il2CppDumper
{
    // Sequence mapping for "mscorlib.dll\0" feature flag identification
    const std::vector<uint8_t> SectionHelper::featureBytes = { 0x6D, 0x73, 0x63, 0x6F, 0x72, 0x6C, 0x69, 0x62, 0x2E, 0x64, 0x6C, 0x6C, 0x00 };

    SectionHelper::SectionHelper(std::shared_ptr<Il2Cpp> il2Cpp, int32_t methodCount, int32_t typeDefinitionsCount, int64_t metadataUsagesCount, int32_t imageCount)
    {
        this->il2Cpp = il2Cpp;
        this->methodCount = methodCount;
        this->typeDefinitionsCount = typeDefinitionsCount;
        this->metadataUsagesCount = metadataUsagesCount;
        this->imageCount = imageCount;
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<Elf32_Phdr>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.p_offset;
            s.offsetEnd = section.p_offset + section.p_filesz;
            s.address = section.p_vaddr;
            s.addressEnd = section.p_vaddr + section.p_memsz;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<Elf64_Phdr>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.p_offset;
            s.offsetEnd = section.p_offset + section.p_filesz;
            s.address = section.p_vaddr;
            s.addressEnd = section.p_vaddr + section.p_memsz;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<MachoSection>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.offset;
            s.offsetEnd = section.offset + section.size;
            s.address = section.addr;
            s.addressEnd = section.addr + section.size;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<MachoSection64Bit>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.offset;
            s.offsetEnd = section.offset + section.size;
            s.address = section.addr;
            s.addressEnd = section.addr + section.size;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, uint64_t imageBase, const std::vector<SectionHeader>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.PointerToRawData;
            s.offsetEnd = section.PointerToRawData + section.SizeOfRawData;
            s.address = section.VirtualAddress + imageBase;
            s.addressEnd = section.VirtualAddress + section.VirtualSize + imageBase;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<NSOSegmentHeader>& sections)
    {
        std::vector<SearchSection> secs;
        for (const auto& section : sections)
        {
            SearchSection s;
            s.offset = section.FileOffset;
            s.offsetEnd = section.FileOffset + section.DecompressedSize;
            s.address = section.MemoryOffset;
            s.addressEnd = section.MemoryOffset + section.DecompressedSize;
            secs.push_back(s);
        }
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSection(SearchSectionType type, const std::vector<SearchSection>& secs)
    {
        SetSectionInternal(type, secs);
    }

    void SectionHelper::SetSectionInternal(SearchSectionType type, const std::vector<SearchSection>& secs)
    {
        switch (type)
        {
            case SearchSectionType::Exec:
                exec = secs;
                break;
            case SearchSectionType::Data:
                data = secs;
                break;
            case SearchSectionType::Bss:
                bss = secs;
                break;
        }
    }

    uint64_t SectionHelper::FindCodeRegistration()
    {
        if (il2Cpp->Version >= 24.2)
        {
            uint64_t codeRegistration = 0;
            
            // Replaced C# dynamic 'is' keyword type casting with standard dynamic_cast mapping behavior
            if (dynamic_cast<ElfBase*>(il2Cpp.get()) != nullptr)
            {
                codeRegistration = FindCodeRegistrationExec();
                if (codeRegistration == 0)
                {
                    codeRegistration = FindCodeRegistrationData();
                }
                else
                {
                    pointerInExec = true;
                }
            }
            else
            {
                codeRegistration = FindCodeRegistrationData();
                if (codeRegistration == 0)
                {
                    codeRegistration = FindCodeRegistrationExec();
                    pointerInExec = true;
                }
            }
            return codeRegistration;
        }
        return FindCodeRegistrationOld();
    }

    uint64_t SectionHelper::FindMetadataRegistration()
    {
        if (il2Cpp->Version < 19)
        {
            return 0;
        }
        if (il2Cpp->Version >= 27)
        {
            return FindMetadataRegistrationV21();
        }
        return FindMetadataRegistrationOld();
    }

    uint64_t SectionHelper::FindCodeRegistrationOld()
    {
        for (const auto& section : data)
        {
            il2Cpp->Position = section.offset;
            while (il2Cpp->Position < section.offsetEnd)
            {
                uint64_t addr = il2Cpp->Position;
                if ((il2Cpp->Is32Bit ? il2Cpp->ReadInt32() : il2Cpp->ReadInt64()) == methodCount)
                {
                    try
                    {
                        uint64_t pointer = il2Cpp->MapVATR<uint64_t>(il2Cpp->ReadUIntPtr(il2Cpp->Is32Bit));
                        if (CheckPointerRangeDataRa(pointer))
                        {
                            std::vector<uint64_t> pointers = il2Cpp->ReadClassArray<uint64_t>(pointer, methodCount);
                            if (CheckPointerRangeExecVa(pointers))
                            {
                                return addr - section.offset + section.address;
                            }
                        }
                    }
                    catch (...)
                    {
                        // Clean omission equivalent to standard generic catch block
                    }
                }
                il2Cpp->Position = addr + il2Cpp->PointerSize;
            }
        }
        return 0ULL;
    }

    uint64_t SectionHelper::FindMetadataRegistrationOld()
    {
        for (const auto& section : data)
        {
            il2Cpp->Position = section.offset;
            uint64_t end = std::min(static_cast<uint64_t>(section.offsetEnd), static_cast<uint64_t>(il2Cpp->Length)) - il2Cpp->PointerSize;
            while (il2Cpp->Position < end)
            {
                uint64_t addr = il2Cpp->Position;
                if (il2Cpp->ReadIntPtr(il2Cpp->Is32Bit) == typeDefinitionsCount)
                {
                    try
                    {
                        il2Cpp->Position += il2Cpp->PointerSize * 2;
                        uint64_t pointer = il2Cpp->MapVATR<uint64_t>(il2Cpp->ReadUIntPtr(il2Cpp->Is32Bit));
                        if (CheckPointerRangeDataRa(pointer))
                        {
                            std::vector<uint64_t> pointers = il2Cpp->ReadClassArray<uint64_t>(pointer, metadataUsagesCount);
                            if (CheckPointerRangeBssVa(pointers))
                            {
                                return addr - il2Cpp->PointerSize * 12 - section.offset + section.address;
                            }
                        }
                    }
                    catch (...)
                    {
                        // Omission behavior verified
                    }
                }
                il2Cpp->Position = addr + il2Cpp->PointerSize;
            }
        }
        return 0ULL;
    }

    uint64_t SectionHelper::FindMetadataRegistrationV21()
    {
        for (const auto& section : data)
        {
            il2Cpp->Position = section.offset;
            uint64_t end = std::min(static_cast<uint64_t>(section.offsetEnd), static_cast<uint64_t>(il2Cpp->Length)) - il2Cpp->PointerSize;
            while (il2Cpp->Position < end)
            {
                uint64_t addr = il2Cpp->Position;
                if ((il2Cpp->Is32Bit ? il2Cpp->ReadInt32() : il2Cpp->ReadInt64()) == typeDefinitionsCount)
                {
                    il2Cpp->Position += il2Cpp->PointerSize;
                    if ((il2Cpp->Is32Bit ? il2Cpp->ReadInt32() : il2Cpp->ReadInt64()) == typeDefinitionsCount)
                    {
                        try
                        {
                            uint64_t pointer = il2Cpp->MapVATR<uint64_t>(il2Cpp->ReadUIntPtr(il2Cpp->Is32Bit));
                            if (CheckPointerRangeDataRa(pointer))
                            {
                                std::vector<uint64_t> pointers = il2Cpp->ReadClassArray<uint64_t>(pointer, typeDefinitionsCount);
                                bool flag;
                                if (pointerInExec)
                                {
                                    flag = CheckPointerRangeExecVa(pointers);
                                }
                                else
                                {
                                    flag = CheckPointerRangeDataVa(pointers);
                                }
                                if (flag)
                                {
                                    return addr - il2Cpp->PointerSize * 10 - section.offset + section.address;
                                }
                            }
                        }
                        catch (...)
                        {
                            // Ignored logic mirror
                        }
                    }
                }
                il2Cpp->Position = addr + il2Cpp->PointerSize;
            }
        }
        return 0ULL;
    }

    // Replaced .Any LINQ loops with lightweight inline standard loop verification bounds
    bool SectionHelper::CheckPointerRangeDataRa(uint64_t pointer)
    {
        for (const auto& x : data) {
            if (pointer >= x.offset && pointer <= x.offsetEnd) return true;
        }
        return false;
    }

    // Replaced .All LINQ blocks with negative breakout iterations
    bool SectionHelper::CheckPointerRangeExecVa(const std::vector<uint64_t>& pointers)
    {
        for (uint64_t x : pointers) {
            bool found = false;
            for (const auto& y : exec) {
                if (x >= y.address && x <= y.addressEnd) { found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }

    bool SectionHelper::CheckPointerRangeDataVa(const std::vector<uint64_t>& pointers)
    {
        for (uint64_t x : pointers) {
            bool found = false;
            for (const auto& y : data) {
                if (x >= y.address && x <= y.addressEnd) { found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }

    bool SectionHelper::CheckPointerRangeBssVa(const std::vector<uint64_t>& pointers)
    {
        for (uint64_t x : pointers) {
            bool found = false;
            for (const auto& y : bss) {
                if (x >= y.address && x <= y.addressEnd) { found = true; break; }
            }
            if (!found) return false;
        }
        return true;
    }

    uint64_t SectionHelper::FindCodeRegistrationData()
    {
        return FindCodeRegistration2019(data);
    }

    uint64_t SectionHelper::FindCodeRegistrationExec()
    {
        return FindCodeRegistration2019(exec);
    }

    uint64_t SectionHelper::FindCodeRegistration2019(const std::vector<SearchSection>& secs)
    {
        for (const auto& sec : secs)
        {
            il2Cpp->Position = sec.offset;
            std::vector<uint8_t> buff = il2Cpp->ReadBytes(static_cast<size_t>(sec.offsetEnd - sec.offset));
            
            // Evaluates occurrences of the target sequence within the raw buffer range
            for (size_t index : SearchBuffer(buff, featureBytes))
            {
                uint64_t dllva = static_cast<uint64_t>(index) + sec.address;
                for (uint64_t refva : FindReference(dllva))
                {
                    for (uint64_t refva2 : FindReference(refva))
                    {
                        if (il2Cpp->Version >= 27)
                        {
                            for (int32_t i = imageCount - 1; i >= 0; i--)
                            {
                                for (uint64_t refva3 : FindReference(refva2 - static_cast<uint64_t>(i) * il2Cpp->PointerSize))
                                {
                                    il2Cpp->Position = il2Cpp->MapVATR<uint64_t>(refva3 - il2Cpp->PointerSize);
                                    if ((il2Cpp->Is32Bit ? il2Cpp->ReadInt32() : il2Cpp->ReadInt64()) == imageCount)
                                    {
                                        if (il2Cpp->Version >= 29)
                                        {
                                            return refva3 - il2Cpp->PointerSize * 14;
                                        }
                                        return refva3 - il2Cpp->PointerSize * 13;
                                    }
                                }
                            }
                        }
                        else
                        {
                            for (int32_t i = 0; i < imageCount; i++)
                            {
                                for (uint64_t refva3 : FindReference(refva2 - static_cast<uint64_t>(i) * il2Cpp->PointerSize))
                                {
                                    return refva3 - il2Cpp->PointerSize * 13;
                                }
                            }
                        }
                    }
                }
            }
        }
        return 0ULL;
    }

    // Explicit state calculation loop tracking replacing the memory context overhead of yield return blocks
    std::vector<uint64_t> SectionHelper::FindReference(uint64_t addr)
    {
        std::vector<uint64_t> references;
        for (const auto& dataSec : data)
        {
            uint64_t position = dataSec.offset;
            uint64_t end = std::min(static_cast<uint64_t>(dataSec.offsetEnd), static_cast<uint64_t>(il2Cpp->Length)) - il2Cpp->PointerSize;
            while (position < end)
            {
                il2Cpp->Position = position;
                if (il2Cpp->ReadUIntPtr(il2Cpp->Is32Bit) == addr)
                {
                    references.push_back(position - dataSec.offset + dataSec.address);
                }
                position += il2Cpp->PointerSize;
            }
        }
        return references;
    }

    // Sub-segment search tracker replacing standard C# Extension methods safely
    std::vector<size_t> SectionHelper::SearchBuffer(const std::vector<uint8_t>& buffer, const std::vector<uint8_t>& pattern)
    {
        std::vector<size_t> indices;
        if (pattern.empty() || buffer.size() < pattern.size()) return indices;

        for (size_t i = 0; i <= buffer.size() - pattern.size(); ++i)
        {
            if (std::memcmp(&buffer[i], pattern.data(), pattern.size()) == 0)
            {
                indices.push_back(i);
            }
        }
        return indices;
    }
}
