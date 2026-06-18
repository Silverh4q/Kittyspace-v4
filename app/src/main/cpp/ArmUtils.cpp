#include "ArmUtils.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace Il2CppDumper {

    std::string ArmUtils::HexToBin(const uint8_t* inst, size_t size) {
        std::string binStr = "";
        binStr.reserve(size * 8);
        for (size_t i = 0; i < size; ++i) {
            for (int j = 7; j >= 0; --j) {
                binStr += ((inst[i] >> j) & 1) ? '1' : '0';
            }
        }
        return binStr;
    }

    uint64_t ArmUtils::ParseBinaryAndSignExtend(const std::string& binStr, size_t start1, size_t len1, size_t start2, size_t len2, int trailingZeros) {
        std::string fragment = binStr.substr(start1, len1) + binStr.substr(start2, len2);
        if (trailingZeros > 0) {
            fragment.append(trailingZeros, '0');
        }
        uint64_t val = std::stoull(fragment, nullptr, 2);
        size_t totalBits = len1 + len2 + trailingZeros;
        uint64_t signBit = 1ULL << (totalBits - 1);
        if (val & signBit) {
            uint64_t mask = (1ULL << totalBits) - 1;
            val |= ~mask;
        }
        return val;
    }

    uint32_t ArmUtils::DecodeMov(const std::vector<uint8_t>& asmBytes) {
        std::string bin = HexToBin(asmBytes.data(), asmBytes.size());
        return static_cast<uint32_t>(std::stoul(bin.substr(11, 16), nullptr, 2));
    }

    uint64_t ArmUtils::DecodeAdr(uint64_t pc, const std::vector<uint8_t>& inst) {
        std::string bin = HexToBin(inst.data(), inst.size());
        uint64_t offsetVal = ParseBinaryAndSignExtend(bin, 8, 19, 1, 2);
        return pc + offsetVal;
    }

    uint64_t ArmUtils::DecodeAdrp(uint64_t pc, const std::vector<uint8_t>& inst) {
        pc &= 0xFFFFFFFFFFFFF000;
        std::string bin = HexToBin(inst.data(), inst.size());
        uint64_t offsetVal = ParseBinaryAndSignExtend(bin, 8, 19, 1, 2, 12);
        return pc + offsetVal;
    }

    uint64_t ArmUtils::DecodeAdd(const std::vector<uint8_t>& inst) {
        std::string bin = HexToBin(inst.data(), inst.size());
        uint64_t val = std::stoull(bin.substr(10, 12), nullptr, 2);
        if (bin[9] == '1') {
            val <<= 12;
        }
        return val;
    }

    bool ArmUtils::IsAdr(const std::vector<uint8_t>& inst) {
        std::string bin = HexToBin(inst.data(), inst.size());
        return bin.substr(0, 1) == "0" && bin.substr(5, 3) == "100";
    }
}
