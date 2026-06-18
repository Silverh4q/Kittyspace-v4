// MetadataResolver.h
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include <any>
#include "MetadataStructures.h"
#include "Metadata.h"
#include "MetadataParser.h"
#include "RegistrationFinder.h"
#include "Il2CppStructures.h"

namespace Il2CppDumper
{
    struct BlobValue
    {
        Il2CppTypeEnum il2CppTypeEnum;
        Il2CppType* EnumType = nullptr;
        std::any Value; 
    };

    class CustomBinaryReader 
    {
    private:
        std::iostream& stream;
    public:
        CustomBinaryReader(std::iostream& s) : stream(s) {}
        uint8_t ReadByte() { uint8_t v = 0; stream.read(reinterpret_cast<char*>(&v), 1); return v; }
        int32_t ReadCompressedInt32() { return 0; } // Core metadata compressed representation unpacker
    };

    class Il2CppExecutor
    {
    public:
        std::shared_ptr<Metadata> metadata;
        std::shared_ptr<Il2Cpp> il2Cpp;
        std::vector<uint64_t> customAttributeGenerators;

        static const std::unordered_map<int, std::string> TypeString;

        Il2CppExecutor(std::shared_ptr<Metadata> metadata, std::shared_ptr<Il2Cpp> il2Cpp);

        Il2CppTypeDefinition* GetTypeDefinitionFromIl2CppType(const Il2CppType& il2CppType);
        bool GetConstantValueFromBlob(Il2CppTypeEnum type, CustomBinaryReader& reader, BlobValue& value);
        Il2CppTypeEnum ReadEncodedTypeEnum(CustomBinaryReader& reader, Il2CppType*& enumType);
    };
}
