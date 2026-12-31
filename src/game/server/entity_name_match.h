#pragma once

#include "tier0/platform.h"

namespace EntityName
{
static DECOMP_NOINLINE bool Matches_140CE36B0(const char* pattern, const char* value)
{
    while (*value && *pattern)
    {
        const byte a = byte(*value);
        const byte b = byte(*pattern);
        if (a != b)
        {
            const char xUp = byte(a + 32);
            const char x = byte(a - 'A') <= 25 ? xUp : byte(a);
            const char yUp = byte(b + 32);
            const char y = byte(b - 'A') <= 25 ? yUp : byte(b);
            if (byte(x) != byte(y))
                break;
        }
        ++value;
        ++pattern;
    }
    if (!*pattern && !*value)
        return true;
    if (*pattern == '*')
    {
        while (*++pattern == '*') {}
        if (!*pattern)
            return true;
        while (*value)
        {
            if (Matches_140CE36B0(pattern, value))
                return true;
            ++value;
        }
    }
    return false;
}
}
