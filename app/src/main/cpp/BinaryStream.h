// BinaryStream.h
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <cstring>
#include <cstdint>

namespace Il2CppDumper
{
    class BinaryStream
    {
    protected:
        std::iostream& stream;

    public:
        // Properties mapping to the file layout
        uint64_t Position = 0;
        uint64_t Length = 0;
        bool Is32Bit = false;

        explicit BinaryStream(std::iostream& stream);
        virtual ~BinaryStream() = default;

        // Core stream seeking controls
        void SetPosition(uint64_t pos);
        void Advance(int64_t offset);

        // Primitive DataType Readers
        uint8_t  ReadByte();
        int8_t   ReadSByte();
        uint16_t ReadUInt16();
        int16_t  ReadInt16();
        uint32_t ReadUInt32();
        int32_t  ReadInt32();
        uint64_t ReadUInt64();
        int64_t  ReadInt64();
        float    ReadSingle();
        double   ReadDouble();
        
        // Native Architecture Independent Pointer Reader
        uint64_t ReadUIntPtr(bool is32Bit);
        int64_t ReadIntPtr(bool is32Bit);

        // Reads a fixed number of bytes from the current position
        std::vector<uint8_t> ReadBytes(size_t count);

        // Reads a fixed null-terminated ASCII string from a specific position
        std::string ReadStringToNull(uint64_t addr);

        // Replicates C# structure instantiation by directly blitting memory blocks from the stream
        template <typename T>
        T ReadClass(uint64_t addr)
        {
            SetPosition(addr);
            return ReadClass<T>();
        }

        template <typename T>
        T ReadClass()
        {
            T instance;
            // Native C++ alternative to C# struct streaming operations
            stream.read(reinterpret_cast<char*>(&instance), sizeof(T));
            Position += sizeof(T);
            return instance;
        }

        // Collection reading methods replacing dynamic C# collections
        template <typename T>
        std::vector<T> ReadClassArray(uint64_t addr, uint64_t count)
        {
            SetPosition(addr);
            std::vector<T> results;
            results.reserve(count);
            for (uint64_t i = 0; i < count; ++i)
            {
                results.push_back(ReadClass<T>());
            }
            return results;
        }
    };
}
