// Dumper engine implementation
#include "../flags.h"
#include "../Il2Cpp.hpp"
#include "Dumper.hpp"
#include <fstream>
#include <sstream>
#include <android/log.h>
#include <cstring>
#include "../KittyMemory.h"
#include "../Config/GlobalSettings.hpp"

#define LOG_TAG "KittyDumperEngine"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace KittyDumper {

    std::string GetInternalTypeName(const char* typeName) {
        if (!typeName) return "unknown";
        if (strcmp(typeName, "Void") == 0 || strcmp(typeName, "System.Void") == 0) return "void";
        if (strcmp(typeName, "Single") == 0 || strcmp(typeName, "System.Single") == 0) return "float";
        if (strcmp(typeName, "Int32") == 0 || strcmp(typeName, "System.Int32") == 0) return "int";
        return typeName;
    }

    std::string GetMethodAccessModifier(uint32_t flags) {
        std::stringstream outPut;
        auto access = flags & METHOD_ATTRIBUTE_MEMBER_ACCESS_MASK;
        switch (access) {
            case METHOD_ATTRIBUTE_PRIVATE:      outPut << "private "; break;
            case METHOD_ATTRIBUTE_PUBLIC:       outPut << "public "; break;
            case METHOD_ATTRIBUTE_FAMILY:       outPut << "protected "; break;
            case METHOD_ATTRIBUTE_ASSEM:
            case METHOD_ATTRIBUTE_FAM_AND_ASSEM: outPut << "internal "; break;
            case METHOD_ATTRIBUTE_FAM_OR_ASSEM:  outPut << "protected internal "; break;
        }
        if (flags & METHOD_ATTRIBUTE_STATIC) outPut << "static ";
        if (flags & METHOD_ATTRIBUTE_ABSTRACT) {
            outPut << "abstract ";
            if ((flags & METHOD_ATTRIBUTE_VTABLE_LAYOUT_MASK) == METHOD_ATTRIBUTE_REUSE_SLOT) outPut << "override ";
        } else if (flags & METHOD_ATTRIBUTE_FINAL) {
            if ((flags & METHOD_ATTRIBUTE_VTABLE_LAYOUT_MASK) == METHOD_ATTRIBUTE_REUSE_SLOT) outPut << "sealed override ";
        } else if (flags & METHOD_ATTRIBUTE_VIRTUAL) {
            if ((flags & METHOD_ATTRIBUTE_VTABLE_LAYOUT_MASK) == METHOD_ATTRIBUTE_NEW_SLOT) outPut << "virtual ";
            else outPut << "override ";
        }
        if (flags & METHOD_ATTRIBUTE_PINVOKE_IMPL) outPut << "extern ";
        return outPut.str();
    }

    std::string DumpFields(const void *klass) {
        std::stringstream output;
        void *iter = nullptr;
        while (auto field = Il2Cpp::il2cpp_class_get_fields(const_cast<void*>(klass), &iter)) {
            output << "\t\t";
            auto fieldName = Il2Cpp::il2cpp_field_get_name(field);
            auto type = Il2Cpp::il2cpp_field_get_type(field);
            auto isEnum = Il2Cpp::il2cpp_class_is_enum(klass);
            auto field_class = Il2Cpp::il2cpp_class_from_type(type);
            auto attrs = Il2Cpp::il2cpp_field_get_flags(field);
            auto access = attrs & FIELD_ATTRIBUTE_FIELD_ACCESS_MASK;
            
            switch (access) {
                case FIELD_ATTRIBUTE_PRIVATE:         output << "private "; break;
                case FIELD_ATTRIBUTE_PUBLIC:          output << "public "; break;
                case FIELD_ATTRIBUTE_FAMILY:          output << "protected "; break;
                case FIELD_ATTRIBUTE_ASSEMBLY:
                case FIELD_ATTRIBUTE_FAM_AND_ASSEM:   output << "internal "; break;
                case FIELD_ATTRIBUTE_FAM_OR_ASSEM:    output << "protected internal "; break;
            }
            if (attrs & FIELD_ATTRIBUTE_LITERAL) {
                output << "const ";
            } else {
                if (attrs & FIELD_ATTRIBUTE_STATIC) output << "static ";
                if (attrs & FIELD_ATTRIBUTE_INIT_ONLY) output << "readonly ";
            }

            auto fixedName = GetInternalTypeName(Il2Cpp::il2cpp_class_get_name(field_class));

            if ((attrs & FIELD_ATTRIBUTE_LITERAL) && isEnum) {
                uint64_t val = 0;
                Il2Cpp::il2cpp_field_static_get_value(field, &val);
                output << fieldName << " = " << std::dec << val << "\n";
            } else {
                output << fixedName << " " << fieldName << "; // 0x" << std::hex << Il2Cpp::il2cpp_field_get_offset(field) << "\n";
            }
        }
        return output.str();
    }

    std::string DumpMethods(const void* klass) {
        std::stringstream output;
        void *iter = nullptr;
        while (auto method = Il2Cpp::il2cpp_class_get_methods(const_cast<void*>(klass), &iter)) {
            auto methodName = Il2Cpp::il2cpp_method_get_name(method);
            bool isCtor = strcmp(methodName, ".ctor") == 0;
            auto returnType = Il2Cpp::il2cpp_method_get_return_type(method);
            auto classFromType = Il2Cpp::il2cpp_class_from_type(const_cast<void *>(returnType));
            auto returnTypeName = Il2Cpp::il2cpp_class_get_name(classFromType);

            if (isCtor) {
                methodName = Il2Cpp::il2cpp_class_get_name(const_cast<void*>(klass));
                returnTypeName = "";
            }

            auto fixedName = GetInternalTypeName(returnTypeName);
            uint32_t iflags = 0;
            auto flags = Il2Cpp::il2cpp_method_get_flags(method, &iflags);
            std::stringstream argStream;

            int paramCount = Il2Cpp::il2cpp_method_get_param_count(method);
            for (int i = 0; i < paramCount; i++) {
                auto parameterType = Il2Cpp::il2cpp_method_get_param(const_cast<void *>(method), i);
                char* parameterTypeName = Il2Cpp::il2cpp_type_get_name(parameterType);
                auto paramName = Il2Cpp::il2cpp_method_get_param_name(method, i);
                argStream << GetInternalTypeName(parameterTypeName) << " " << (paramName ? paramName : "");
                if(i < paramCount - 1) argStream << ", ";
            }

            auto methodPointer = *(void**) method;
            auto va = reinterpret_cast<uint64_t>(methodPointer);
            static uint64_t base = KittyMemory::getLibraryBaseAddress("libil2cpp.so");
            uint64_t rva = (va >= base) ? (va - base) : 0;

            output << "\t\t// VA: 0x" << std::hex << va
                   << " | RVA: 0x" << std::hex << rva << "\n\t\t" << GetMethodAccessModifier(flags) << fixedName << (isCtor ? "" : " ")
                   << methodName << "(" << argStream.str() << ")" << " {\t} \n \n";
        }
        return output.str();
    }

    std::string DumpImage(const void* image) {
        std::stringstream output;
        auto classCount = Il2Cpp::il2cpp_image_get_class_count(image);
        for(size_t i = 0; i < classCount; ++i) {
            auto klass = Il2Cpp::il2cpp_image_get_class(image, i);
            if (!klass) continue;
            auto namespaze = Il2Cpp::il2cpp_class_get_namespace(const_cast<void*>(klass));
            auto name = Il2Cpp::il2cpp_class_get_name(const_cast<void*>(klass));
            auto methods = DumpMethods(klass);
            auto fields = DumpFields(klass);
            std::string type = Il2Cpp::il2cpp_class_is_enum(klass) ? "enum " : "class ";
            auto parent = Il2Cpp::il2cpp_class_get_parent(const_cast<void*>(klass));
            bool hasParent = (parent != nullptr);
            output << "// " << Il2Cpp::il2cpp_image_get_name(image) << "\n";
            output << "namespace " << (namespaze ? namespaze : "") << "\n{\n"
                   << "\t" << type << (name ? name : "") << (hasParent ? " : " : "")
                   << (hasParent ? Il2Cpp::il2cpp_class_get_name(parent) : "") << "\n\t{\n"
                   << methods << fields << "\t}\n}\n";
        }
        return output.str();
    }
    
    bool DumpNextAssembly(size_t index, const std::string& packagePath) {
        void* domain = Il2Cpp::il2cpp_domain_get();
        if (!domain) return false;
        size_t assemblyCount = 0;
        const void** assemblies = Il2Cpp::il2cpp_domain_get_assemblies(domain, &assemblyCount);
        if (!assemblies || index >= assemblyCount) return false;

        const void* assembly = assemblies[index];
        if (!assembly) return false;
        const void* image = Il2Cpp::il2cpp_assembly_get_image(assembly);
        if (!image) return false;

        auto directory = std::string("/storage/emulated/0/Android/data/")
                               .append(packagePath)
                               .append("/dump.cs");
        
        std::ofstream outputStream(directory, std::ios::app);
        if (!outputStream.is_open()) return false;
        outputStream << DumpImage(image);
        outputStream.close();
        return true;
    }

    void PerformDump(const std::string& packagePath) {
        LOGI("Starting actual dump engine to: %s", packagePath.c_str());
        
        void* domain = Il2Cpp::il2cpp_domain_get();
        if (!domain) {
            LOGE("Could not get domain");
            return;
        }

        size_t assemblyCount = 0;
        const void** assemblies = Il2Cpp::il2cpp_domain_get_assemblies(domain, &assemblyCount);
        if (!assemblies) {
            LOGE("Could not get assemblies");
            return;
        }

        auto directory = std::string("/storage/emulated/0/Android/data/")
                               .append(packagePath)
                               .append("/dump.cs");
        
        std::ofstream outputStream(directory);
        if (!outputStream.is_open()) {
            LOGE("Failed to open dump file at %s", directory.c_str());
            return;
        }

        for (size_t i = 0; i < assemblyCount; ++i) {
            const void* assembly = assemblies[i];
            if (!assembly) continue;
            const void* image = Il2Cpp::il2cpp_assembly_get_image(assembly);
            if (!image) continue;
            outputStream << DumpImage(image);
        }

        outputStream.close();
        LOGI("Dump successfully written to %s", directory.c_str());
    }
}
