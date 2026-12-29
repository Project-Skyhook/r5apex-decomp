// Source Engine tier1: PeekStringLength implementation.
#include <intrin.h>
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

extern "C" ptrdiff_t PeekWhitespace_14047DEA0(Buffer*);

static FORCEINLINE bool IsSpace(byte c)
{
    if (c < 9)
        return false;
    _ReadWriteBarrier();
    return c <= 13 || c == 32;
}

// @decomp va=0x14047df70 symbol=PeekStringLength_14047DF70 status=cleaned name=PeekStringLength subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t PeekStringLength_14047DF70(Buffer* b)
{
    if (b->error)
        return 0;
    ptrdiff_t offset = 0;
    if (b->flags & 1)
        offset = PeekWhitespace_14047DEA0(b);
    ptrdiff_t start = offset;
    for (;;)
    {
        ptrdiff_t size = 128;
        if (!CheckPeek(b, offset, size))
        {
            if (offset == start)
                return 0;
            return offset - start + 1;
        }
        const byte* p = b->data + (b->get + offset - b->offset);
        if (!(b->flags & 1))
        {
            for (ptrdiff_t i = 0; i < size; ++i)
            {
                if (!p[i])
                    return i + offset - start + 1;
            }
        }
        else
        {
            for (ptrdiff_t i = 0; i < size; ++i)
            {
                byte c = p[i];
                if (IsSpace(c) || !c)
                    return i + offset - start + 1;
            }
        }
        offset += size;
    }
}
