// Actual Dumper Logic
#include <string>

namespace KittyDumper {
    void PerformDump(const std::string& packagePath);
    bool DumpNextAssembly(size_t index, const std::string& packagePath);
    std::string GetInternalTypeName(const char* typeName);
    std::string GetMethodAccessModifier(uint32_t flags);
    std::string DumpFields(const void *klass);
    std::string DumpMethods(const void* klass);
    std::string DumpImage(const void* image);
}