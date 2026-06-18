#include "RegistrationFinder.h"

namespace Il2CppDumper
{
    Il2Cpp::Il2Cpp(std::iostream& stream) : BinaryStream(stream) {}

    void Il2Cpp::SetProperties(double version, int64_t metadataUsagesCount)
    {
        Version = version;
        this->metadataUsagesCount = metadataUsagesCount;
    }

    bool Il2Cpp::AutoPlusInit(uint64_t codeRegistration, uint64_t metadataRegistration)
    {
        if (codeRegistration != 0)
        {
            uint32_t limit = IsWebAssemblyMemory() ? 0x35000U : 0x50000U;
            if (Version >= 24.2)
            {
                pCodeRegistration = MapVATR<Il2CppCodeRegistration>(codeRegistration);
                if (Version == 31)
                {
                    if (pCodeRegistration.genericMethodPointersCount > limit)
                    {
                        codeRegistration -= PointerSize * 2;
                    }
                    else
                    {
                        Version = 29;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                }
                if (Version == 29)
                {
                    if (pCodeRegistration.genericMethodPointersCount > limit)
                    {
                        Version = 29.1;
                        codeRegistration -= PointerSize * 2;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                }
                if (Version == 27)
                {
                    if (pCodeRegistration.reversePInvokeWrapperCount > limit)
                    {
                        Version = 27.1;
                        codeRegistration -= PointerSize;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                }
                if (Version == 24.4)
                {
                    codeRegistration -= PointerSize * 2;
                    if (pCodeRegistration.reversePInvokeWrapperCount > limit)
                    {
                        Version = 24.5;
                        codeRegistration -= PointerSize;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                }
                if (Version == 24.2)
                {
                    if (pCodeRegistration.interopDataCount == 0)
                    {
                        Version = 24.3;
                        codeRegistration -= PointerSize * 2;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                }
            }
        }
        
        printf("CodeRegistration : %llx\n", (unsigned long long)codeRegistration);
        printf("MetadataRegistration : %llx\n", (unsigned long long)metadataRegistration);
        
        if (codeRegistration != 0 && metadataRegistration != 0)
        {
            Init(codeRegistration, metadataRegistration);
            return true;
        }
        return false;
    }

    void Il2Cpp::Init(uint64_t codeRegistration, uint64_t metadataRegistration)
    {
        pCodeRegistration = MapVATR<Il2CppCodeRegistration>(codeRegistration);
        uint32_t limit = IsWebAssemblyMemory() ? 0x35000U : 0x50000U;
        
        if (Version == 27 && pCodeRegistration.invokerPointersCount > limit)
        {
            Version = 27.1;
            std::cout << "Change il2cpp version to: " << Version << std::endl;
            pCodeRegistration = MapVATR<Il2CppCodeRegistration>(codeRegistration);
        }
        if (Version == 27.1)
        {
            std::vector<uint64_t> pCodeGenModules = MapVATR<uint64_t>(pCodeRegistration.codeGenModules, pCodeRegistration.codeGenModulesCount);
            for (const auto& pCodeGenModule : pCodeGenModules)
            {
                auto codeGenModule = MapVATR<Il2CppCodeGenModule>(pCodeGenModule);
                if (codeGenModule.rgctxsCount > 0)
                {
                    std::vector<Il2CppRGCTXDefinition> rgctxs = MapVATR<Il2CppRGCTXDefinition>(codeGenModule.rgctxs, codeGenModule.rgctxsCount);
                    
                    // C# All() lambda block replacement logic
                    bool allMatch = true;
                    for (const auto& x : rgctxs) {
                        if (x.data.rgctxDataDummy <= static_cast<int32_t>(limit)) {
                            allMatch = false;
                            break;
                        }
                    }
                    if (allMatch)
                    {
                        Version = 27.2;
                        std::cout << "Change il2cpp version to: " << Version << std::endl;
                    }
                    break;
                }
            }
        }
        if (Version == 24.4 && pCodeRegistration.invokerPointersCount > limit)
        {
            Version = 24.5;
            std::cout << "Change il2cpp version to: " << Version << std::endl;
            pCodeRegistration = MapVATR<Il2CppCodeRegistration>(codeRegistration);
        }
        if (Version == 24.2 && pCodeRegistration.codeGenModules == 0)
        {
            Version = 24.3;
            std::cout << "Change il2cpp version to: " << Version << std::endl;
            pCodeRegistration = MapVATR<Il2CppCodeRegistration>(codeRegistration);
        }
        
        pMetadataRegistration = MapVATR<Il2CppMetadataRegistration>(metadataRegistration);
        genericMethodPointers = MapVATR<uint64_t>(pCodeRegistration.genericMethodPointers, pCodeRegistration.genericMethodPointersCount);
        invokerPointers = MapVATR<uint64_t>(pCodeRegistration.invokerPointers, pCodeRegistration.invokerPointersCount);
        
        if (Version < 27)
        {
            customAttributeGenerators = MapVATR<uint64_t>(pCodeRegistration.customAttributeGenerators, pCodeRegistration.customAttributeCount);
        }
        if (Version > 16 && Version < 27)
        {
            metadataUsages = MapVATR<uint64_t>(pMetadataRegistration.metadataUsages, metadataUsagesCount);
        }
        if (Version >= 22)
        {
            if (pCodeRegistration.reversePInvokeWrapperCount != 0)
                reversePInvokeWrappers = MapVATR<uint64_t>(pCodeRegistration.reversePInvokeWrappers, pCodeRegistration.reversePInvokeWrapperCount);
            if (pCodeRegistration.unresolvedVirtualCallCount != 0)
                unresolvedVirtualCallPointers = MapVATR<uint64_t>(pCodeRegistration.unresolvedVirtualCallPointers, pCodeRegistration.unresolvedVirtualCallCount);
        }
        
        genericInstPointers = MapVATR<uint64_t>(pMetadataRegistration.genericInsts, pMetadataRegistration.genericInstsCount);
        
        // Replaced Array.ConvertAll transformation with standard structural mapping loop execution
        genericInsts.clear();
        genericInsts.reserve(genericInstPointers.size());
        for (uint64_t ptr : genericInstPointers) {
            genericInsts.push_back(MapVATR<Il2CppGenericInst>(ptr));
        }

        fieldOffsetsArePointers = Version > 21;
        if (Version == 21)
        {
            std::vector<uint32_t> fieldTest = MapVATR<uint32_t>(pMetadataRegistration.fieldOffsets, 6);
            fieldOffsetsArePointers = fieldTest[0] == 0 && fieldTest[1] == 0 && fieldTest[2] == 0 && fieldTest[3] == 0 && fieldTest[4] == 0 && fieldTest[5] > 0;
        }
        if (fieldOffsetsArePointers)
        {
            fieldOffsets = MapVATR<uint64_t>(pMetadataRegistration.fieldOffsets, pMetadataRegistration.fieldOffsetsCount);
        }
        else
        {
            std::vector<uint32_t> temporaryOffsets = MapVATR<uint32_t>(pMetadataRegistration.fieldOffsets, pMetadataRegistration.fieldOffsetsCount);
            fieldOffsets.clear();
            fieldOffsets.reserve(temporaryOffsets.size());
            for (uint32_t val : temporaryOffsets) {
                fieldOffsets.push_back(static_cast<uint64_t>(val));
            }
        }
        
        std::vector<uint64_t> pTypes = MapVATR<uint64_t>(pMetadataRegistration.types, pMetadataRegistration.typesCount);
        types.resize(pMetadataRegistration.typesCount);
        typeDic.clear();
        for (int32_t i = 0; i < pMetadataRegistration.typesCount; ++i)
        {
            types[i] = MapVATR<Il2CppType>(pTypes[i]);
            types[i].Init(Version);
            typeDic[pTypes[i]] = types[i];
        }
        
        if (Version >= 24.2)
        {
            std::vector<uint64_t> pCodeGenModules = MapVATR<uint64_t>(pCodeRegistration.codeGenModules, pCodeRegistration.codeGenModulesCount);
            codeGenModules.clear();
            codeGenModuleMethodPointers.clear();
            rgctxsDictionary.clear();
            
            for (const auto& pCodeGenModule : pCodeGenModules)
            {
                auto codeGenModule = MapVATR<Il2CppCodeGenModule>(pCodeGenModule);
                std::string moduleName = ReadStringToNull(MapVATR<uint64_t>(codeGenModule.moduleName));
                codeGenModules[moduleName] = codeGenModule;
                
                std::vector<uint64_t> currentMethodPointers;
                try
                {
                    currentMethodPointers = MapVATR<uint64_t>(codeGenModule.methodPointers, codeGenModule.methodPointerCount);
                }
                catch (...)
                {
                    currentMethodPointers.resize(codeGenModule.methodPointerCount, 0);
                }
                codeGenModuleMethodPointers[moduleName] = currentMethodPointers;

                std::unordered_map<uint32_t, std::vector<Il2CppRGCTXDefinition>> rgctxsDefDictionary;
                if (codeGenModule.rgctxsCount > 0)
                {
                    std::vector<Il2CppRGCTXDefinition> rgctxs = MapVATR<Il2CppRGCTXDefinition>(codeGenModule.rgctxs, codeGenModule.rgctxsCount);
                    std::vector<Il2CppTokenRangePair> rgctxRanges = MapVATR<Il2CppTokenRangePair>(codeGenModule.rgctxRanges, codeGenModule.rgctxRangesCount);
                    for (const auto& rgctxRange : rgctxRanges)
                    {
                        std::vector<Il2CppRGCTXDefinition> rgctxDefs(rgctxRange.range.length);
                        
                        // C# Array.Copy safely converted to standard memory copying blocks
                        std::memcpy(rgctxDefs.data(), &rgctxs[rgctxRange.range.start], rgctxRange.range.length * sizeof(Il2CppRGCTXDefinition));
                        rgctxsDefDictionary[rgctxRange.token] = rgctxDefs;
                    }
                }
                rgctxsDictionary[moduleName] = rgctxsDefDictionary;
            }
        }
        else
        {
            methodPointers = MapVATR<uint64_t>(pCodeRegistration.methodPointers, pCodeRegistration.methodPointersCount);
        }
        
        genericMethodTable = MapVATR<Il2CppGenericMethodFunctionsDefinitions>(pMetadataRegistration.genericMethodTable, pMetadataRegistration.genericMethodTableCount);
        methodSpecs = MapVATR<Il2CppMethodSpec>(pMetadataRegistration.methodSpecs, pMetadataRegistration.methodSpecsCount);
        
        methodDefinitionMethodSpecs.clear();
        methodSpecGenericMethodPointers.clear();
        for (const auto& table : genericMethodTable)
        {
            const auto& methodSpec = methodSpecs[table.genericMethodIndex];
            int32_t methodDefinitionIndex = methodSpec.methodDefinitionIndex;
            
            methodDefinitionMethodSpecs[methodDefinitionIndex].push_back(methodSpec);
            methodSpecGenericMethodPointers[methodSpec] = genericMethodPointers[table.indices.methodIndex];
        }
    }

    int32_t Il2Cpp::GetFieldOffsetFromIndex(int32_t typeIndex, int32_t fieldIndexInType, int32_t fieldIndex, bool isValueType, bool isStatic)
    {
        try
        {
            int32_t offset = -1;
            if (fieldOffsetsArePointers)
            {
                uint64_t ptr = fieldOffsets[typeIndex];
                if (ptr > 0)
                {
                    Position = MapVATR<uint64_t>(ptr) + 4UL * static_cast<uint64_t>(fieldIndexInType);
                    offset = ReadInt32();
                }
            }
            else
            {
                offset = static_cast<int32_t>(fieldOffsets[fieldIndex]);
            }
            if (offset > 0)
            {
                if (isValueType && !isStatic)
                {
                    if (Is32Bit)
                    {
                        offset -= 8;
                    }
                    else
                    {
                        offset -= 16;
                    }
                }
            }
            return offset;
        }
        catch (...)
        {
            return -1;
        }
    }

    Il2CppType* Il2Cpp::GetIl2CppType(uint64_t pointer)
    {
        auto it = typeDic.find(pointer);
        if (it == typeDic.end())
        {
            return nullptr;
        }
        return &(it->second);
    }

    uint64_t Il2Cpp::GetMethodPointer(const std::string& imageName, const Il2CppMethodDefinition& methodDef)
    {
        if (Version >= 24.2)
        {
            uint32_t methodToken = methodDef.token;
            const auto& ptrs = codeGenModuleMethodPointers[imageName];
            uint32_t methodPointerIndex = methodToken & 0x00FFFFFFU;
            return ptrs[methodPointerIndex - 1];
        }
        else
        {
            int32_t methodIndex = methodDef.methodIndex;
            if (methodIndex >= 0)
            {
                return methodPointers[methodIndex];
            }
        }
        return 0;
    }

    uint64_t Il2Cpp::GetRVA(uint64_t pointer)
    {
        return pointer;
    }
}
