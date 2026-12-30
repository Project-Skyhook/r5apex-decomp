#pragma once

#include "tier0/platform.h"

namespace EntityName
{
static FORCEINLINE byte Lower(byte value)
{
    return byte(value - 'A') <= 25 ? byte(value + 32) : value;
}

static DECOMP_NOINLINE bool Matches_140CE36B0(const char* pattern, const char* value)
{
    while (*value && *pattern)
    {
        if (*value != *pattern && Lower(*value) != Lower(*pattern))
            break;
        ++value;
        ++pattern;
    }
    if (!*pattern)
        return !*value;
    if (*pattern != '*')
        return false;
    while (*pattern == '*')
        ++pattern;
    if (!*pattern)
        return true;
    while (*value)
    {
        if (Matches_140CE36B0(pattern, value))
            return true;
        ++value;
    }
    return false;
}
}
