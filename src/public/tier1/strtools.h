#pragma once

#include "tier0/platform.h"

// Source Engine tier1 string utility declarations
extern "C" {
int Q_stricmp(const char* s1, const char* s2);
int Q_strnicmp(const char* s1, const char* s2, int n);
}

namespace StringTools
{
static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static FORCEINLINE const char* FindInsensitive(const char* text, const char* search)
{
    if (!text || !search)
        return nullptr;
    for (const char* current = text; *current; ++current)
    {
        if (Lower(*current) != Lower(*search))
            continue;
        const char* match = current + 1;
        const char* test = search + 1;
        while (*test)
        {
            if (!*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
        }
        if (!*test)
            return current;
    }
    return nullptr;
}
} // namespace StringTools
