// MetadataStructures.h
#pragma once

#include <cstdint>
#include <string>

namespace Il2CppDumper
{
    struct Il2CppGlobalMetadataHeader
    {
        uint32_t sanity;
        int32_t version;
        uint32_t stringLiteralOffset; 
        int32_t stringLiteralSize;
        uint32_t stringLiteralDataOffset;
        int32_t stringLiteralDataSize;
        uint32_t stringOffset; 
        int32_t stringSize;
        uint32_t eventsOffset; 
        int32_t eventsSize;
        uint32_t propertiesOffset; 
        int32_t propertiesSize;
        uint32_t methodsOffset; 
        int32_t methodsSize;
        uint32_t parameterDefaultValuesOffset; 
        int32_t parameterDefaultValuesSize;
        uint32_t fieldDefaultValuesOffset; 
        int32_t fieldDefaultValuesSize;
        uint32_t fieldAndParameterDefaultValueDataOffset; 
        int32_t fieldAndParameterDefaultValueDataSize;
        int32_t fieldMarshaledSizesOffset; 
        int32_t fieldMarshaledSizesSize;
        uint32_t parametersOffset; 
        int32_t parametersSize;
        uint32_t fieldsOffset; 
        int32_t fieldsSize;
        uint32_t genericParametersOffset; 
        int32_t genericParametersSize;
        uint32_t imagesOffset;
        int32_t imagesSize;
    };

    struct Il2CppImageDefinition
    {
        uint32_t nameIndex;
        int32_t assemblyIndex;
        int32_t typeStart;
        uint32_t typeCount;
        int32_t exportedTypeStart;
        uint32_t exportedTypeCount;
        int32_t customAttributeStart;
        uint32_t customAttributeCount;
        uint32_t token;
    };

    struct Il2CppAssemblyNameDefinition
    {
        uint32_t nameIndex;
        uint32_t cultureIndex;
        uint32_t hashValueIndex;
        uint32_t publicKeyIndex;
        uint32_t hash_alg;
        int32_t hash_len;
        uint32_t flags;
        int32_t major;
        int32_t minor;
        int32_t build;
        int32_t revision;
        uint8_t public_key_token[8];
    };

    struct Il2CppAssemblyDefinition
    {
        uint32_t imageIndex;
        uint32_t token;
        int32_t customAttributeIndex;
        uint32_t nameIndex;
        uint32_t cultureIndex;
        uint32_t publicKeyIndex;
        uint32_t hash_alg;
        int32_t hash_len;
        uint32_t flags;
        int32_t major;
        int32_t minor;
        int32_t build;
        int32_t revision;
        uint8_t public_key_token[8];
    };

    struct Il2CppTypeDefinition
    {
        uint32_t nameIndex;
        uint32_t namespaceIndex;
        int32_t byvalTypeIndex;
        int32_t declaringTypeIndex;
        int32_t parentIndex;
        int32_t elementTypeIndex;
        int32_t genericContainerIndex;
        uint32_t flags;
        int32_t fieldStart;
        int32_t methodStart;
        int32_t parameterStart;
        int32_t propertyStart;
        int32_t eventStart;
        int32_t nestedTypesStart;
        int32_t interfacesStart;
        int32_t vtableStart;
        int32_t interfaceOffsetsStart;
        uint16_t methodCount;
        uint16_t propertyCount;
        uint16_t fieldCount;
        uint16_t eventCount;
        uint16_t nestedTypeCount;
        uint16_t vtableCount;
        uint16_t interfacesCount;
        uint16_t interfaceOffsetsCount;
        uint32_t bitfield;
        uint32_t token;
    };

    struct Il2CppMethodDefinition
    {
        uint32_t nameIndex;
        int32_t declaringType;
        int32_t returnType;
        int32_t parameterStart;
        int32_t genericContainerIndex;
        uint32_t token;
        uint16_t flags;
        uint16_t iflags;
        uint16_t slot;
        uint16_t parameterCount;
        int32_t methodIndex;
    };

    struct Il2CppParameterDefinition
    {
        uint32_t nameIndex;
        uint32_t token;
        int32_t typeIndex;
    };

    struct Il2CppFieldDefinition
    {
        uint32_t nameIndex;
        int32_t typeIndex;
        uint32_t token;
    };

    struct Il2CppPropertyDefinition
    {
        uint32_t nameIndex;
        int32_t get;
        int32_t set;
        uint32_t attrs;
        uint32_t token;
    };

    struct Il2CppCustomAttributeTypeRange
    {
        uint32_t token;
        int32_t start;
        int32_t count;
    };

    struct Il2CppCustomAttributeDataRange
    {
        uint32_t token;
        uint32_t start;
    };

    struct Il2CppFieldDefaultValue
    {
        int32_t fieldIndex;
        int32_t typeIndex;
        int32_t dataIndex;
    };

    struct Il2CppParameterDefaultValue
    {
        int32_t parameterIndex;
        int32_t typeIndex;
        int32_t dataIndex;
    };

    struct Il2CppStringLiteral
    {
        uint32_t length;
        uint32_t dataIndex;
    };

    struct Il2CppEventDefinition
    {
        uint32_t nameIndex;
        int32_t typeIndex;
        int32_t add;
        int32_t remove;
        int32_t raise;
        uint32_t token;
    };

    struct Il2CppGenericContainer
    {
        int32_t ownerIndex;
        int32_t type_argc;
        int32_t genericParameterStart;
    };

    struct Il2CppFieldRef
    {
        int32_t typeIndex;
        int32_t fieldIndex;
    };

    struct Il2CppGenericParameter
    {
        int32_t ownerIndex;
        uint32_t nameIndex;
        uint16_t constraintsStart;
        uint16_t constraintsCount;
        uint16_t num;
        uint16_t flags;
        uint32_t token;
    };

    struct Il2CppMetadataUsageList
    {
        uint32_t start;
        uint32_t count;
    };

    struct Il2CppMetadataUsagePair
    {
        uint32_t destinationIndex;
        uint32_t encodedSourceIndex;
    };

    enum class Il2CppRGCTXDataType : uint32_t
    {
        IL2CPP_RGCTX_DATA_INVALID,
        IL2CPP_RGCTX_DATA_TYPE,
        IL2CPP_RGCTX_DATA_CLASS,
        IL2CPP_RGCTX_DATA_METHOD,
        IL2CPP_RGCTX_DATA_ARRAY,
        IL2CPP_RGCTX_DATA_CONSTRAINED,
    };

    struct Il2CppRGCTXDefinitionData
    {
        int32_t rgctxDataDummy;
        int32_t methodIndex() const { return rgctxDataDummy; }
        int32_t typeIndex() const { return rgctxDataDummy; }
    };

    struct Il2CppRGCTXDefinition
    {
        int32_t type_pre29;
        uint64_t type_post29;
        Il2CppRGCTXDefinitionData data;
        uint64_t _data;

        Il2CppRGCTXDataType type() const 
        { 
            return type_post29 == 0 ? static_cast<Il2CppRGCTXDataType>(type_pre29) : static_cast<Il2CppRGCTXDataType>(type_post29); 
        }
    };
}
