#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <memory>
#include <unordered_map>
#include <map>
#include <functional>
#include <any>
#include <stdexcept>
#include <cstring>
#include <cstdint>
#include <typeindex>

namespace Il2CppDumper {

    struct VersionAttribute {
        double Min;
        double Max;
    };

    struct ArrayLengthAttribute {
        size_t Length;
    };

    struct FieldInfo {
        std::string Name;
        std::type_index FieldType;
        bool IsPrimitive;
        bool IsEnum;
        bool IsArray;
        size_t SizeOfPrimitive;
        std::vector<VersionAttribute> VersionAttributes;
        bool HasArrayLength;
        size_t StaticArrayLength;

        std::function<void(std::any& instance, std::any value)> SetValue;
        std::function<std::any(std::any& instance)> GetValue;
    };

    inline std::unordered_map<std::type_index, std::vector<FieldInfo>> TypeReflectionRegistry;

    class BinaryReader {
    public:
        double Version = 0.0;
        bool Is32Bit = false;
        uint64_t ImageBase = 0;

    protected:
        std::iostream& stream;

    public:
        BinaryReader(std::iostream& stream) : stream(stream) {}
        virtual ~BinaryReader() = default;

        uint64_t Position = 0;
        uint64_t Length = 0;

        uint8_t ReadByte() {
            uint8_t value = 0;
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(&value), 1);
            Position += 1;
            return value;
        }

        uint32_t ReadUInt32() {
            uint32_t value = 0;
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(&value), 4);
            Position += 4;
            return value;
        }

        int32_t ReadInt32() {
            int32_t value = 0;
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(&value), 4);
            Position += 4;
            return value;
        }

        uint64_t ReadUIntPtr() {
            if (Is32Bit) return ReadUInt32();
            uint64_t value = 0;
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(&value), 8);
            Position += 8;
            return value;
        }

        int64_t ReadIntPtr() {
            if (Is32Bit) return ReadInt32();
            int64_t value = 0;
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(&value), 8);
            Position += 8;
            return value;
        }

        std::vector<uint8_t> ReadBytes(size_t count) {
            std::vector<uint8_t> buffer(count);
            stream.seekg(Position);
            stream.read(reinterpret_cast<char*>(buffer.data()), count);
            Position += count;
            return buffer;
        }
    };
}
