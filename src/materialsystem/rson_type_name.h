#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace Rson
{
static FORCEINLINE const char* TypeName(u32 mask)
{
    unsigned long idx;
    u32 scalar = mask & ~(1u << 12);
    u32 pos = _BitScanReverse(&idx, scalar) ? static_cast<u32>(idx) : ~0u;
    const char* singleNames[9] = {
        "a null",
        "a string",
        "a value",
        "an object",
        "a bool",
        "an integer",
        "a signed integer",
        "an unsigned integer",
        "a double"
    };
    const char* arrayNames[9] = {
        "an array of nulls",
        "an array of strings",
        "an array of values",
        "an array of objects",
        "an array of bools",
        "an array of integers",
        "an array of signed integers",
        "an array of unsigned integers",
        "an array of doubles"
    };
    const char** table = ((mask >> 12) & 1) ? arrayNames : singleNames;
    return table[static_cast<s64>(pos)];
}
}
