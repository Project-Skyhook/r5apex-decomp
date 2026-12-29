// Source Engine tier1: V_strnicmp implementation.
#include "tier0/platform.h"
#include <ctype.h>

// @decomp va=0x14047c3d0 symbol=CompareNoCaseN_14047C3D0 status=cleaned name=V_strnicmp subsys=engine_core
extern "C" DECOMP_NOINLINE int CompareNoCaseN_14047C3D0(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++;
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            break;
    }
    return 0;
}
