// BinaryStream.cpp
#include "BinaryStream.h"

namespace Il2CppDumper
{
    BinaryStream::BinaryStream(std::iostream& stream) : stream(stream)
    {
        // Automatically fetch total file size boundary limit
        stream.seekg(0, std::ios::end);
        Length = stream.tellg();
        stream.seekg(0, std::ios::beg);
        Position = 0;
    }

    void BinaryStream::SetPosition(uint64_t pos)
    {
        if (pos > Length)
        {
            throw std::out_of_range("BinaryStream execution error: Request target offset bounds overflow.");
        }
        Position = pos;
        stream.seekg(static_cast<std::streamoff>(Position), std::ios::beg);
        stream.seekp(static_cast<std::streamoff>(Position), std::ios::beg);
    }

    void BinaryStream::Advance(int64_t offset)
    {
        SetPosition(Position + offset);
    }

    uint8_t BinaryStream::ReadByte()
    {
        uint8_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 1);
        Position += 1;
        return val;
    }

    int8_t BinaryStream::ReadSByte()
    {
        int8_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 1);
        Position += 1;
        return val;
    }

    uint16_t BinaryStream::ReadUInt16()
    {
        uint16_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 2);
        Position += 2;
        return val;
    }

    int16_t BinaryStream::ReadInt16()
    {
        int16_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 2);
        Position += 2;
        return val;
    }

    uint32_t BinaryStream::ReadUInt32()
    {
        uint32_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 4);
        Position += 4;
        return val;
    }

    int32_t BinaryStream::ReadInt32()
    {
        int32_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 4);
        Position += 4;
        return val;
    }

    uint64_t BinaryStream::ReadUInt64()
    {
        uint64_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 8);
        Position += 8;
        return val;
    }

    int64_t BinaryStream::ReadInt64()
    {
        int64_t val = 0;
        stream.read(reinterpret_cast<char*>(&val), 8);
        Position += 8;
        return val;
    }

    float BinaryStream::ReadSingle()
    {
        float val = 0.0f;
        stream.read(reinterpret_cast<char*>(&val), 4);
        Position += 4;
        return val;
    }

    double BinaryStream::ReadDouble()
    {
        double val = 0.0;
        stream.read(reinterpret_cast<char*>(&val), 8);
        Position += 8;
        return val;
    }

    uint64_t BinaryStream::ReadUIntPtr(bool is32Bit)
    {
        if (is32Bit)
        {
            return static_cast<uint64_t>(ReadUInt32());
        }
        return ReadUInt64();
    }

    int64_t BinaryStream::ReadIntPtr(bool is32Bit)
    {
        if (is32Bit)
        {
            return static_cast<int64_t>(ReadInt32());
        }
        return ReadInt64();
    }

    std::vector<uint8_t> BinaryStream::ReadBytes(size_t count)
    {
        std::vector<uint8_t> val(count);
        stream.read(reinterpret_cast<char*>(val.data()), count);
        Position += count;
        return val;
    }

    std::string BinaryStream::ReadStringToNull(uint64_t addr)
    {
        uint64_t originalPos = Position;
        SetPosition(addr);

        std::string result = "";
        char ch;
        while (stream.get(ch) && ch != '\0')
        {
            result.push_back(ch);
        }
        
        // Restore original position tracking layout context
        SetPosition(originalPos);
        return result;
    }
}
