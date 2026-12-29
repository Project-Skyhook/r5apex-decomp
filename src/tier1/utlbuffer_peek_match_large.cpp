// Source Engine tier1: PeekMatch implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);
static FORCEINLINE int Compare(const char* first, const char* second, ptrdiff_t n)
{
    while (n-- > 0)
    {
        char c = *second;
        if (*first != c)
            return *first < c ? -1 : 1;
        if (!*first)
            return 0;
        ++first;
        ++second;
    }
    return 0;
}

static FORCEINLINE bool CheckPeek(Buffer* b, ptrdiff_t n)
{
    if (b->error & 2)
        return false;
    bool ok = CheckGet_14047E850(b, n);
    b->error &= ~2;
    return ok;
}

// @decomp va=0x14047e250 symbol=PeekMatch_14047E250 status=cleaned name=PeekMatch subsys=engine_core
extern "C" DECOMP_NOINLINE bool PeekMatch_14047E250(Buffer* b, ptrdiff_t, const char* text, ptrdiff_t n)
{
    if (!CheckPeek(b, n))
        return false;
    return Compare(reinterpret_cast<const char*>(b->data + (b->get - b->offset)), text, n) == 0;
}
