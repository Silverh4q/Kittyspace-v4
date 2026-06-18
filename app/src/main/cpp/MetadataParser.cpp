#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <map>
#include <stdexcept>
#include <memory>
#include <algorithm>

// Assuming BinaryStream and the data structures are defined in their respective headers
#include "BinaryStream.h"
#include "MetadataStructures.h" 

namespace Il2CppDumper
{
    // C# Enums parsed via cast maps cleanly to scoped enum classes
    enum class Il2CppMetadataUsage : uint32_t 
    {
        Invalid = 0,
        Type = 1,
        Method = 2,
        Field = 3,
        StringLiteral = 4,
        MethodRef = 5,
        TypeRef = 6
    };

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
        std::vector<Il2CppStringLiteral> stringLiterals;
        std::vector<int32_t> attributeTypes;
        std::vector<int32_t> interfaceIndices;
        std::vector<int32_t> nestedTypeIndices;
        std::vector<Il2CppEventDefinition> eventDefs;
        std::vector<Il2CppGenericContainer> genericContainers;
        std::vector<Il2CppFieldRef> fieldRefs;
        std::vector<Il2CppGenericParameter> genericParameters;
        std::vector<int32_t> constraintIndices;
        std::vector<uint32_t> vtableMethods;
        std::vector<Il2CppRGCTXDefinition> rgctxEntries;
        int64_t metadataUsagesCount = 0;

        std::map<Il2CppMetadataUsage, std::map<uint32_t, uint32_t>> metadataUsageDic;

    private:
        std::unordered_map<int32_t, Il2CppFieldDefaultValue> fieldDefaultValuesDic;
        std::unordered_map<int32_t, Il2CppParameterDefaultValue> parameterDefaultValuesDic;
        std::unordered_map<uint32_t, std::string> stringCache;
        
        // Simulating the nested image reference map hierarchy
        // Outer key: Pointer or instance representation of an image definition
        std::unordered_map<uint32_t, std::unordered_map<uint32_t, int32_t>> attributeTypeRangesDic; 

        std::vector<Il2CppMetadataUsageList> metadataUsageLists;
        std::vector<Il2CppMetadataUsagePair> metadataUsagePairs;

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

    private:
        void ProcessingMetadataUsage();
        
        template<typename T>
        std::vector<T> ReadMetadataClassArray(uint32_t addr, int32_t count);
        
        int32_t SizeOf(const std::string& typeName);
    };
}
