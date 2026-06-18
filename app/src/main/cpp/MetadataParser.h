#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include "BinaryStream.h"
#include "MetadataStructures.h"

namespace Il2CppDumper
{
    enum class Il2CppMetadataUsage : uint32_t 
    {
        Invalid = 0,
        Type = 1,
        Method = 2,
        Field = 3,
        StringLiteral = 4,
        MethodRef = 5,
        TypeRef = 6
    };
}
