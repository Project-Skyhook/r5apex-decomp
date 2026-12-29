// Source Engine tier1: FindKeyValues implementation.
#include "tier0/platform.h"

static FORCEINLINE byte Lower(byte c)
{
    return byte(c - 'A') <= 25 ? byte(c + 32) : c;
}

static FORCEINLINE const char* Find(const char* text, const char* search, ptrdiff_t remaining)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text, --remaining)
    {
        if (remaining <= 0)
            return nullptr;
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
        const char* test = search + 1;
        ptrdiff_t length = remaining - 1;
        while (*test)
        {
            if (length <= 0 || !*match)
                return nullptr;
            if (Lower(*match) != Lower(*test))
                break;
            ++match;
            ++test;
            --length;
        }
        if (!*test)
            return text;
    }
    return nullptr;
}

// @decomp va=0x14047c990 symbol=FindKeyValues_14047C990 status=cleaned name=FindKeyValues subsys=engine_core
extern "C" DECOMP_NOINLINE const char* FindKeyValues_14047C990(const char* text)
{
    return Find(text, "keyvalues2", 256);
}
