// Source Engine tier1: PeekLineLength implementation.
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

static FORCEINLINE bool CheckPeek(Buffer* b, ptrdiff_t offset, ptrdiff_t& size)
{
    if (b->get + offset >= b->maxPut)
        return false;
    if (b->get + offset + size > b->maxPut)
        size = b->maxPut - b->get - offset;
    if (!(b->error & 2))
    {
        CheckGet(b, offset + size);
        b->error &= ~2;
    }
    ptrdiff_t available = b->maxPut - b->get;
    if (available < size)
        size = available;
    return size != 0;
}

// @decomp va=0x14047e0e0 symbol=PeekLineLength_14047E0E0 status=cleaned name=PeekLineLength subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t PeekLineLength_14047E0E0(Buffer* b)
{
    if (b->error)
        return 0;
    ptrdiff_t offset = 0;
    for (;;)
    {
        ptrdiff_t size = 128;
        if (!CheckPeek(b, offset, size))
        {
            if (!offset)
                return 0;
            return offset + 1;
        }
        const byte* p = b->data + (b->get + offset - b->offset);
        for (ptrdiff_t i = 0; i < size; ++i)
        {
            if (p[i] == '\n' || p[i] == '\r')
            {
                if ((p[i] == '\n' && i + 1 != size && p[i + 1] == '\r') ||
                    (p[i] == '\r' && i + 1 != size && p[i + 1] == '\n'))
                    return offset + i + 3;
                return offset + i + 2;
            }
            if (!p[i])
                return offset + i + 1;
        }
        offset += size;
    }
}
