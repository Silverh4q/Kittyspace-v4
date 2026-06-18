// MetadataResolver.cpp
#include "MetadataResolver.h"

namespace Il2CppDumper
{
    const std::unordered_map<int, std::string> Il2CppExecutor::TypeString = {
        {1, "void"}, {2, "bool"}, {3, "char"}, {4, "sbyte"}, {5, "byte"},
        {6, "short"}, {7, "ushort"}, {8, "int"}, {9, "uint"}, {10, "long"},
        {11, "ulong"}, {12, "float"}, {13, "double"}, {14, "string"},
        {22, "TypedReference"}, {24, "IntPtr"}, {25, "UIntPtr"}, {28, "object"}
    };

    Il2CppExecutor::Il2CppExecutor(std::shared_ptr<Metadata> metadata, std::shared_ptr<Il2Cpp> il2Cpp)
    {
        this->metadata = metadata;
        this->il2Cpp = il2Cpp;

        if (il2Cpp->Version >= 27 && il2Cpp->Version < 29)
        {
            size_t totalCount = 0;
            for (const auto& x : metadata->imageDefs) {
                totalCount += x.customAttributeCount;
            }
            customAttributeGenerators.resize(totalCount, 0);

            for (const auto& imageDef : metadata->imageDefs)
            {
                std::string imageDefName = metadata->GetStringFromIndex(imageDef.nameIndex);
                if (il2Cpp->codeGenModules.find(imageDefName) != il2Cpp->codeGenModules.end()) {
                    auto codeGenModule = il2Cpp->codeGenModules[imageDefName];
                    // Dynamic configuration processing logic here...
                }
            }
        }
    }

    Il2CppTypeDefinition* Il2CppExecutor::GetTypeDefinitionFromIl2CppType(const Il2CppType& il2CppType)
    {
        if (il2CppType.datapoint != 0 && il2CppType.datapoint < metadata->typeDefs.size()) {
            return &(metadata->typeDefs[il2CppType.datapoint]);
        }
        return nullptr;
    }

    bool Il2CppExecutor::GetConstantValueFromBlob(Il2CppTypeEnum type, CustomBinaryReader& reader, BlobValue& value)
    {
        switch (type)
        {
            case Il2CppTypeEnum::IL2CPP_TYPE_ARRAY:
            case Il2CppTypeEnum::IL2CPP_TYPE_SZARRAY:
                {
                    Il2CppType* enumType = nullptr;
                    auto elementType = ReadEncodedTypeEnum(reader, enumType);
                    int32_t arrayLen = reader.ReadCompressedInt32();
                    if (arrayLen > 0) {
                        std::vector<BlobValue> array(arrayLen);
                        for (int32_t i = 0; i < arrayLen; ++i) {
                            BlobValue data;
                            GetConstantValueFromBlob(elementType, reader, data);
                            data.il2CppTypeEnum = elementType;
                            data.EnumType = enumType;
                            array[i] = data;
                        }
                        value.Value = array;
                    }
                    return true;
                }
            case Il2CppTypeEnum::IL2CPP_TYPE_IL2CPP_TYPE_INDEX:
                {
                    int32_t typeIndex = reader.ReadCompressedInt32();
                    if (typeIndex == -1) {
                        value.Value = std::any();
                    } else {
                        value.Value = &(il2Cpp->types[typeIndex]);
                    }
                    return true;
                }
            default:
                value.Value = std::any();
                return false;
        }
    }

    Il2CppTypeEnum Il2CppExecutor::ReadEncodedTypeEnum(CustomBinaryReader& reader, Il2CppType*& enumType)
    {
        enumType = nullptr;
        auto type = static_cast<Il2CppTypeEnum>(reader.ReadByte());
        if (type == Il2CppTypeEnum::IL2CPP_TYPE_ENUM)
        {
            int32_t enumTypeIndex = reader.ReadCompressedInt32();
            enumType = &(il2Cpp->types[enumTypeIndex]);
            auto typeDef = GetTypeDefinitionFromIl2CppType(*enumType);
            if (typeDef != nullptr && typeDef->elementTypeIndex < il2Cpp->types.size()) {
                type = il2Cpp->types[typeDef->elementTypeIndex].type;
            }
        }
        return type;
    }
}
