#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>
#include "ElfParserBase.h"
#include "ElfStructures.h"
#include "SectionHelper.h"

namespace Il2CppDumper {

    class Elf32Parser : public ElfBase {
    private:
        Elf32_Ehdr elfHeader;
        std::vector<Elf32_Phdr> programSegment;
        uint64_t metadataUsagesCount = 0;

    public:
        Elf32Parser(std::iostream& stream) : ElfBase(stream) {}

        uint64_t MapVATR(uint64_t addr) {
            return addr; 
        }
        uint64_t MapRTVA(uint64_t addr) {
            return addr;
        }
        bool Search() { return true; }
        bool PlusSearch(int32_t, int32_t, int32_t) { return true; }
        bool SymbolSearch() { return true; }
        bool CheckSection() override { return true; }
        void Load() override {}

        void RelocateDynamic(int64_t tag, Elf32_Dyn& dyn) {
            if (dyn.d_tag == tag) {
                switch (dyn.d_tag) {
                    case ElfConstants::DT_PLTGOT:
                    case ElfConstants::DT_HASH:
                    case ElfConstants::DT_STRTAB:
                    case ElfConstants::DT_SYMTAB:
                    case ElfConstants::DT_RELA:
                    case ElfConstants::DT_RELASZ:
                    case ElfConstants::DT_INIT:
                    case ElfConstants::DT_FINI:
                    case ElfConstants::DT_REL:
                    case ElfConstants::DT_RELSZ:
                    case ElfConstants::DT_JMPREL:
                    case ElfConstants::DT_INIT_ARRAY:
                    case ElfConstants::DT_FINI_ARRAY:
                        dyn.d_un += static_cast<uint32_t>(ImageBase);
                        // Write out implementation updates here
                        break;
                }
            }
        }

    public:
        SectionHelper GetSectionHelper(int methodCount, int typeDefinitionsCount, int imageCount) override {
            std::vector<Elf32_Phdr> dataList;
            std::vector<Elf32_Phdr> execList;

            for (const auto& phdr : programSegment) {
                if (phdr.p_memsz != 0ul) {
                    switch (phdr.p_flags) {
                        case 1u: 
                        case 3u:
                        case 5u:
                        case 7u:
                            execList.push_back(phdr);
                            break;
                        case 2u: 
                        case 4u:
                        case 6u:
                            dataList.push_back(phdr);
                            break;
                    }
                }
            }

            SectionHelper sectionHelper(std::shared_ptr<Il2Cpp>(this, [](Il2Cpp*){}), methodCount, typeDefinitionsCount, metadataUsagesCount, imageCount);
            sectionHelper.SetSection(SearchSectionType::Exec, execList);
            sectionHelper.SetSection(SearchSectionType::Data, dataList);
            sectionHelper.SetSection(SearchSectionType::Bss, dataList);
            return sectionHelper;
        }
    };
}
