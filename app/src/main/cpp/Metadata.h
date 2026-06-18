#pragma once

#include "BinaryStream.h"
#include "MetadataStructures.h"
#include <vector>
#include <string>
#include <unordered_map>

namespace Il2CppDumper
{
    class Metadata : public BinaryStream
    {
    public:
        double Version;
        Il2CppGlobalMetadataHeader header;
        std::vector<Il2CppImageDefinition> imageDefs;
        std::vector<Il2CppAssemblyDefinition> assemblyDefs;
        std::vector<Il2CppTypeDefinition> typeDefs;
        std::vector<Il2CppMethodDefinition> methodDefs;
        std::vector<Il2CppParameterDefinition> parameterDefs;
        std::vector<Il2CppFieldDefinition> fieldDefs;
        std::vector<Il2CppPropertyDefinition> propertyDefs;
        std::vector<Il2CppCustomAttributeTypeRange> attributeTypeRanges;
        std::vector<Il2CppCustomAttributeDataRange> attributeDataRanges;
        
        std::unordered_map<int32_t, Il2CppFieldDefaultValue> fieldDefaultValuesDic;
        std::unordered_map<int32_t, Il2CppParameterDefaultValue> parameterDefaultValuesDic;
        std::unordered_map<uint32_t, std::string> stringCache;
        std::unordered_map<uint32_t, std::unordered_map<uint32_t, int32_t>> attributeTypeRangesDic; 

        std::vector<Il2CppMetadataUsageList> metadataUsageLists;
        std::vector<Il2CppMetadataUsagePair> metadataUsagePairs;
        long metadataUsagesCount = 0;

    public:
        Metadata(std::iostream& stream);

        bool GetFieldDefaultValueFromIndex(int32_t index, Il2CppFieldDefaultValue& value);
        bool GetParameterDefaultValueFromIndex(int32_t index, Il2CppParameterDefaultValue& value);
        uint32_t GetDefaultValueFromIndex(int32_t index);
        std::string GetStringFromIndex(uint32_t index);
        int32_t GetCustomAttributeIndex(const Il2CppImageDefinition& imageDef, int32_t customAttributeIndex, uint32_t token);
        std::string GetStringLiteralFromIndex(uint32_t index);

        static uint32_t GetEncodedIndexType(uint32_t index);
        uint32_t GetDecodedMethodIndex(uint32_t index);
        int32_t SizeOf(const std::string& typeName);
    };
}
