// Source Engine tier1: V_stristr implementation.
#include "tier0/platform.h"

static FORCEINLINE byte Lower(byte c)
{
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

// @decomp va=0x14047c870 symbol=V_stristr_14047C870 status=cleaned name=V_stristr subsys=engine_core
extern "C" DECOMP_NOINLINE const char* V_stristr_14047C870(const char* text, const char* search)
{
    if (!text || !search)
        return nullptr;
    for (; *text; ++text)
    {
        if (Lower(*text) != Lower(*search))
            continue;
        const char* match = text + 1;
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
            return text;
    }
    return nullptr;
}
