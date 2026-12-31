#pragma once
#include "tier0/pointer_bits.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace TokenParser
{
constexpr int Capacity = 2048;

template<class T>
static FORCEINLINE void InitBreakSet(bool& init, T (&breakSet)[256])
{
    if (init)
    {
        init = false;
        Clear_14119FFD0(breakSet, 0, sizeof(breakSet));
        for (const char* p = "{}()'"; *p; ++p)
            breakSet[*p] = true;
    }
}
}
