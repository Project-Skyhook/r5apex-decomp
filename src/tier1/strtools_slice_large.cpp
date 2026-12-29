// Source Engine tier1: V_StrSlice implementation.
#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x14047d680 symbol=V_StrSlice_14047D680 status=cleaned name=V_StrSlice subsys=engine_core
extern "C" DECOMP_NOINLINE void V_StrSlice_14047D680(const char* text, ptrdiff_t start, ptrdiff_t end, char* out)
{
    ptrdiff_t length = strlen(text);
    if (start < 0)
        start = length - (-start % length);
    else if (start >= length)
    {
        *out = 0;
        return;
    }
    if (end < 0)
        end = length - (-end % length);
    else if (end > length)
        end %= length;
    if (end <= start)
    {
        *out = 0;
        return;
    }
    ptrdiff_t count = end - start;
    if (count <= 255)
    {
        memcpy(out, text + start, count);
        out[count] = 0;
    }
    else
    {
        memcpy(out, text + start, 255);
        out[255] = 0;
    }
}
