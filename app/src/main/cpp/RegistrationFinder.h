// RegistrationFinder.h
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include "Il2CppStructures.h" 
#include <unordered_map>
#include <memory>
#include "BinaryStream.h" 
#include "MetadataStructures.h"

namespace Il2CppDumper
{
    class SectionHelper; // Forward declaration to avoid circular dependencies

    class Il2Cpp : public BinaryStream
    {
    public:
        double Version = 0.0;
        bool Is32Bit = false;
        uint64_t ImageBase = 0;
        long metadataUsagesCount = 0;
        unsigned int PointerSize = 8;

        Il2CppCodeRegistration pCodeRegistration;
        Il2CppMetadataRegistration pMetadataRegistration;
        bool fieldOffsetsArePointers;
        std::unordered_map<std::string, std::unordered_map<uint32_t, std::vector<Il2CppRGCTXDefinition>>> rgctxsDictionary;
        std::vector<Il2CppGenericMethodFunctionsDefinitions> genericMethodTable;
        std::unordered_map<int32_t, std::vector<Il2CppMethodSpec>> methodDefinitionMethodSpecs;
        std::unordered_map<Il2CppMethodSpec, uint64_t> methodSpecGenericMethodPointers;
        std::vector<uint64_t> methodPointers;
        std::vector<uint64_t> genericMethodPointers;
        std::vector<uint64_t> invokerPointers;
        std::vector<uint64_t> customAttributeGenerators;
        std::vector<uint64_t> reversePInvokeWrappers;
        std::vector<uint64_t> unresolvedVirtualCallPointers;
        std::vector<uint64_t> fieldOffsets;
        std::vector<Il2CppType> types;
        
        std::unordered_map<uint64_t, Il2CppType> typeDic;
        std::vector<uint64_t> metadataUsages;
        std::vector<uint64_t> genericInstPointers;
        std::vector<Il2CppGenericInst> genericInsts;
        std::vector<Il2CppMethodSpec> methodSpecs;
        
        std::unordered_map<std::string, Il2CppCodeGenModule> codeGenModules;
        std::unordered_map<std::string, std::vector<uint64_t>> codeGenModuleMethodPointers;

        Il2Cpp(std::iostream& stream);
        virtual ~Il2Cpp() = default;

        void SetProperties(double version, int64_t metadataUsagesCount);
        bool AutoPlusInit(uint64_t codeRegistration, uint64_t metadataRegistration);
        void Init(uint64_t codeRegistration, uint64_t metadataRegistration);
        bool IsWebAssemblyMemory() { return false; }
        
        int32_t GetFieldOffsetFromIndex(int32_t typeIndex, int32_t fieldIndexInType, int32_t fieldIndex, bool isValueType, bool isStatic);
        Il2CppType* GetIl2CppType(uint64_t pointer);
        uint64_t GetMethodPointer(const std::string& imageName, const Il2CppMethodDefinition& methodDef);
        
        virtual uint64_t GetRVA(uint64_t pointer);
        virtual SectionHelper GetSectionHelper(int32_t methodCount, int32_t typeDefinitionsCount, int32_t imageCount) = 0;
        virtual bool CheckDump() = 0;

        template<typename T>
        T MapVATR(uint64_t addr) {
            return ReadClass<T>(addr);
        }

        template<typename T>
        std::vector<T> MapVATR(uint64_t addr, uint64_t count) {
            return ReadClassArray<T>(addr, count);
        }
    };
}
