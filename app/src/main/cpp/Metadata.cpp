#include "Metadata.h"
#include <stdexcept>

namespace Il2CppDumper
{
    Metadata::Metadata(std::iostream& stream) : BinaryStream(stream)
    {
        uint32_t sanity = ReadUInt32();
        if (sanity != 0xFAB11BAF)
        {
            throw std::runtime_error("ERROR: Metadata file supplied is not valid metadata file.");
        }
        
        int32_t version = ReadInt32();
        if (version < 16 || version > 31)
        {
            throw std::runtime_error("ERROR: Metadata file supplied is not a supported version.");
        }
        
        Version = static_cast<double>(version);
        header = ReadClass<Il2CppGlobalMetadataHeader>(0);
    }

    uint32_t Metadata::GetEncodedIndexType(uint32_t index)
    {
        return index >> 29;
    }

    uint32_t Metadata::GetDecodedMethodIndex(uint32_t index)
    {
        if (Version >= 27)
        {
            return (index & 0x1FFFFFFEU) >> 1;
        }
        return index & 0x1FFFFFFFU;
    }

    int32_t Metadata::SizeOf(const std::string& typeName)
    {
        if (typeName.find("Il2CppImageDefinition") != std::string::npos) {
            return (Version >= 24.1) ? 24 : 20; 
        }
        if (typeName.find("Il2CppAssemblyDefinition") != std::string::npos) {
            return (Version >= 24.1) ? 64 : 60;
        }
        if (typeName.find("Il2CppTypeDefinition") != std::string::npos) return 52;
        if (typeName.find("Il2CppMethodDefinition") != std::string::npos) return 36;
        return 0;
    }

    bool Metadata::GetFieldDefaultValueFromIndex(int32_t index, Il2CppFieldDefaultValue& value) { return false; }
    bool Metadata::GetParameterDefaultValueFromIndex(int32_t index, Il2CppParameterDefaultValue& value) { return false; }
    std::string Metadata::GetStringFromIndex(uint32_t index) { return ""; }
}
