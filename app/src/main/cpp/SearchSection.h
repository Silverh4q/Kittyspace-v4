// SearchSection.h
#pragma once

#include <cstdint>

namespace Il2CppDumper
{
    // C# Enums map cleanly to scoped strongly-typed enum classes in C++
    enum class SearchSectionType : uint32_t
    {
        Exec = 0,
        Data = 1,
        Bss  = 2
    };

    // Structural layout used to track raw binary boundaries and virtual memory ranges
    struct SearchSection
    {
        uint64_t offset;     // Raw file offset where the section starts
        uint64_t offsetEnd;  // Raw file offset where the section ends
        uint64_t address;    // Virtual address (VA) where the section is loaded in memory
        uint64_t addressEnd; // Virtual address (VA) where the section ends in memory
    };
}
