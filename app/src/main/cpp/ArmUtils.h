#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace Il2CppDumper {

    class ArmUtils {
    public:
        static uint32_t DecodeMov(const std::vector<uint8_t>& asmBytes);
        static uint64_t DecodeAdr(uint64_t pc, const std::vector<uint8_t>& inst);
        static uint64_t DecodeAdrp(uint64_t pc, const std::vector<uint8_t>& inst);
        static uint64_t DecodeAdd(const std::vector<uint8_t>& inst);
        static bool IsAdr(const std::vector<uint8_t>& inst);

    private:
        static std::string HexToBin(const uint8_t* inst, size_t size);
        static uint64_t ParseBinaryAndSignExtend(
            const std::string& binStr,
            size_t start1,
            size_t len1,
            size_t start2,
            size_t len2,
            int trailingZeros = 0
        );
    };

}
