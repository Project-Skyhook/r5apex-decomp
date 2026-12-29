// Source Engine: Scans ahead across leading whitespace inside a CUtlBuffer.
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
static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool CheckPeek(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    bool ok = CheckGet(b, size);
    b->error &= ~2;
    return ok;
}

// @decomp va=0x14047dea0 symbol=PeekWhitespace_14047DEA0 status=cleaned name=CUtlBuffer_PeekWhitespace subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t PeekWhitespace_14047DEA0(Buffer* b)
{
    ptrdiff_t n = 0;
    if (!(b->flags & 1) || b->error)
        return 0;
    while (CheckPeek(b, n + 1))
    {
        int c = b->data[b->get - b->offset + n];
        if (c < 9 || (c > 13 && c != 32))
            break;
        ++n;
    }
    return n;
}
