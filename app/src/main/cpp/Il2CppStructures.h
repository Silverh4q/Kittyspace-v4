#pragma once

#include <cstdint>
#include <vector>

namespace Il2CppDumper
{
    struct Il2CppCodeRegistration
    {
        uint64_t methodPointersCount;
        uint64_t methodPointers;
        uint64_t delegateWrappersFromNativeToManagedCount;
        uint64_t delegateWrappersFromNativeToManaged;
        uint64_t reversePInvokeWrapperCount;
        uint64_t reversePInvokeWrappers;
        uint64_t delegateWrappersFromManagedToNativeCount;
        uint64_t delegateWrappersFromManagedToNative;
        uint64_t marshalingFunctionsCount;
        uint64_t marshalingFunctions;
        uint64_t ccwMarshalingFunctionsCount;
        uint64_t ccwMarshalingFunctions;
        uint64_t genericMethodPointersCount;
        uint64_t genericMethodPointers;
        uint64_t invokerPointersCount;
        uint64_t invokerPointers;
        int64_t customAttributeCount;
        uint64_t customAttributeGenerators;
        uint64_t unresolvedVirtualCallCount;
        uint64_t unresolvedVirtualCallPointers;
        uint64_t interopDataCount;
        uint64_t interopData;
        uint64_t codeGenModulesCount;
        uint64_t codeGenModules;
    };

    struct Il2CppMetadataRegistration
    {
        int32_t genericAsmQualNamesCount;
        uint64_t genericAsmQualNames;
        int32_t genericInstsCount;
        uint64_t genericInsts;
        int32_t genericMethodTableCount;
        uint64_t genericMethodTable;
        int32_t typesCount;
        uint64_t types;
        int32_t methodSpecsCount;
        uint64_t methodSpecs;
        int32_t fieldOffsetsCount;
        uint64_t fieldOffsets;
        int32_t typeDefinitionsSizesCount;
        uint64_t typeDefinitionsSizes;
        uint64_t metadataUsages;
    };

    enum class Il2CppTypeEnum : uint8_t
    {
        IL2CPP_TYPE_END = 0x00,
        IL2CPP_TYPE_VOID = 0x01,
        IL2CPP_TYPE_BOOLEAN = 0x02,
        IL2CPP_TYPE_CHAR = 0x03,
        IL2CPP_TYPE_I1 = 0x04,
        IL2CPP_TYPE_U1 = 0x05,
        IL2CPP_TYPE_I2 = 0x06,
        IL2CPP_TYPE_U2 = 0x07,
        IL2CPP_TYPE_I4 = 0x08,
        IL2CPP_TYPE_U4 = 0x09,
        IL2CPP_TYPE_I8 = 0x0a,
        IL2CPP_TYPE_U8 = 0x0b,
        IL2CPP_TYPE_R4 = 0x0c,
        IL2CPP_TYPE_R8 = 0x0d,
        IL2CPP_TYPE_STRING = 0x0e,
        IL2CPP_TYPE_PTR = 0x0f,
        IL2CPP_TYPE_BYREF = 0x10,
        IL2CPP_TYPE_VALUETYPE = 0x11,
        IL2CPP_TYPE_CLASS = 0x12,
        IL2CPP_TYPE_VAR = 0x13,
        IL2CPP_TYPE_ARRAY = 0x14,
        IL2CPP_TYPE_GENERICINST = 0x15,
        IL2CPP_TYPE_TYPEDBYREF = 0x16,
        IL2CPP_TYPE_I = 0x18,
        IL2CPP_TYPE_U = 0x19,
        IL2CPP_TYPE_FNPTR = 0x1b,
        IL2CPP_TYPE_OBJECT = 0x1c,
        IL2CPP_TYPE_SZARRAY = 0x1d,
        IL2CPP_TYPE_MVAR = 0x1e,
        IL2CPP_TYPE_CMOD_REQD = 0x1f,
        IL2CPP_TYPE_CMOD_OPT = 0x20,
        IL2CPP_TYPE_INTERNAL = 0x21,
        IL2CPP_TYPE_MODIFIER = 0x40,
        IL2CPP_TYPE_SENTINEL = 0x41,
        IL2CPP_TYPE_PINNED = 0x42,
        IL2CPP_TYPE_ENUM = 0x55,
        IL2CPP_TYPE_IL2CPP_TYPE_INDEX = 0xff
    };

    struct Il2CppType
    {
        uint64_t datapoint;
        uint16_t bits;
        Il2CppTypeEnum type;
        uint8_t mods;

        void Init(double version) {
            if (version >= 27.0) {
                type = static_cast<Il2CppTypeEnum>((bits >> 8) & 0xFF);
            } else {
                type = static_cast<Il2CppTypeEnum>(bits & 0xFF);
            }
        }
    };

    struct Il2CppGenericInst
    {
        uint64_t type_argv;
        uint32_t type_argc;
    };

    struct Il2CppGenericMethodIndices
    {
        int32_t methodIndex;
        int32_t invokerIndex;
        int32_t adjustorThunk;
    };

    struct Il2CppGenericMethodFunctionsDefinitions
    {
        int32_t genericMethodIndex;
        Il2CppGenericMethodIndices indices;
    };

    struct Il2CppMethodSpec
    {
        int32_t methodDefinitionIndex;
        int32_t classIndexIndex;
        int32_t methodIndexIndex;

        bool operator==(const Il2CppMethodSpec& other) const {
            return methodDefinitionIndex == other.methodDefinitionIndex &&
                   classIndexIndex == other.classIndexIndex &&
                   methodIndexIndex == other.methodIndexIndex;
        }
    };

    struct Il2CppTokenRangePair
    {
        uint32_t token;
        struct {
            int32_t start;
            int32_t length;
        } range;
    };

    struct Il2CppCodeGenModule
    {
        uint64_t moduleName;
        int64_t methodPointerCount;
        uint64_t methodPointers;
        int64_t adjustorThunkCount;
        uint64_t adjustorThunks;
        uint64_t invokerIndices;
        uint64_t reversePInvokeWrapperCount;
        uint64_t reversePInvokeWrapperIndices;
        int64_t rgctxRangesCount;
        uint64_t rgctxRanges;
        int64_t rgctxsCount;
        uint64_t rgctxs;
        uint64_t debuggerMetadata;
        uint64_t customAttributeCacheGenerator;
        uint64_t moduleInitializer;
        uint64_t staticConstructorTypeIndices;
        uint64_t metadataRegistration;
        uint64_t codeRegistaration;
    };

    struct Il2CppRange
    {
        int32_t start;
        int32_t length;
    };
}

namespace std {
    template<>
    struct hash<Il2CppDumper::Il2CppMethodSpec> {
        size_t operator()(const Il2CppDumper::Il2CppMethodSpec& x) const {
            return ((hash<int32_t>()(x.methodDefinitionIndex) ^
                    (hash<int32_t>()(x.classIndexIndex) << 1)) >> 1) ^
                    (hash<int32_t>()(x.methodIndexIndex) << 1);
        }
    };
}
