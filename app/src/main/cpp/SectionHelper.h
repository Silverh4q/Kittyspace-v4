#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

// Ensure all target executable structure definitions are loaded
#include "SearchSection.h"
#include "Il2CppStructures.h"
#include "MetadataStructures.h"
#include "RegistrationFinder.h"
#include "ElfStructures.h"
#include "ElfParserBase.h"

namespace Il2CppDumper
{
    struct MachoSection { uint32_t offset; uint32_t size; uint32_t addr; };
    struct MachoSection64Bit { uint64_t offset; uint64_t size; uint64_t addr; };
    struct SectionHeader { uint32_t PointerToRawData; uint32_t SizeOfRawData; uint32_t VirtualAddress; uint32_t VirtualSize; };
    struct NSOSegmentHeader { uint32_t FileOffset; uint32_t DecompressedSize; uint32_t MemoryOffset; };


    class SectionHelper
    {
    private:
        std::vector<SearchSection> exec;
        std::vector<SearchSection> data;
        std::vector<SearchSection> bss;
        
        std::shared_ptr<Il2Cpp> il2Cpp;
        int32_t methodCount;
        int32_t typeDefinitionsCount;
        int64_t metadataUsagesCount;
        int32_t imageCount;
        bool pointerInExec = false;

        static const std::vector<uint8_t> featureBytes;

    public:
        // C# Property encapsulation translated directly to public inline vector getters
        const std::vector<SearchSection>& Exec() const { return exec; }
        const std::vector<SearchSection>& Data() const { return data; }
        const std::vector<SearchSection>& Bss() const { return bss; }

        SectionHelper(std::shared_ptr<Il2Cpp> il2Cpp, int32_t methodCount, int32_t typeDefinitionsCount, int64_t metadataUsagesCount, int32_t imageCount);

        // Core platform overloaded segment setups matching the footprint exactly
        void SetSection(SearchSectionType type, const std::vector<Elf32_Phdr>& sections);
        void SetSection(SearchSectionType type, const std::vector<Elf64_Phdr>& sections);
        void SetSection(SearchSectionType type, const std::vector<MachoSection>& sections);
        void SetSection(SearchSectionType type, const std::vector<MachoSection64Bit>& sections);
        void SetSection(SearchSectionType type, uint64_t imageBase, const std::vector<SectionHeader>& sections);
        void SetSection(SearchSectionType type, const std::vector<NSOSegmentHeader>& sections);
        void SetSection(SearchSectionType type, const std::vector<SearchSection>& secs);

        uint64_t FindCodeRegistration();
        uint64_t FindMetadataRegistration();

    private:
        void SetSectionInternal(SearchSectionType type, const std::vector<SearchSection>& secs);
        uint64_t FindCodeRegistrationOld();
        uint64_t FindMetadataRegistrationOld();
        uint64_t FindMetadataRegistrationV21();
        
        bool CheckPointerRangeDataRa(uint64_t pointer);
        bool CheckPointerRangeExecVa(const std::vector<uint64_t>& pointers);
        bool CheckPointerRangeDataVa(const std::vector<uint64_t>& pointers);
        bool CheckPointerRangeBssVa(const std::vector<uint64_t>& pointers);

        uint64_t FindCodeRegistrationData();
        uint64_t FindCodeRegistrationExec();
        uint64_t FindCodeRegistration2019(const std::vector<SearchSection>& secs);
        
        // Replaced C# yield return signatures with a concrete tracking list processor
        std::vector<uint64_t> FindReference(uint64_t addr);
        
        // Internal helper utility to perform sub-byte sequence searching over custom buffers
        std::vector<size_t> SearchBuffer(const std::vector<uint8_t>& buffer, const std::vector<uint8_t>& pattern);
    };
}
