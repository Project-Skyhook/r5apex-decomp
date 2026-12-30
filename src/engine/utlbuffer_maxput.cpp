#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    s64 capacity;
    s64 grow, get, put;
    byte error, flags;
    s64 maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*overflow)(Buffer*, int);
};
}

// @decomp va=0x14047f070 symbol=UtlBuffer_SetMaxPut status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void UtlBuffer_SetMaxPut(Buffer* buffer, s64 pos)
{
    if (pos <= buffer->maxPut)
        return;
    if (!(buffer->flags & 8) && !(buffer->error & 1))
    {
        s64 put = buffer->put;
        if ((put < buffer->offset || buffer->capacity < put - buffer->offset + 1) && !buffer->overflow(buffer, 1))
        {
            buffer->error |= 1;
            _ReadWriteBarrier();
            buffer->error &= ~1;
        }
        else
            buffer->data[pos - buffer->offset] = 0;
    }
    buffer->maxPut = pos;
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

// @decomp va=0x14047dca0 symbol=Buffer_EatWhiteSpace status=cleaned name=CUtlBuffer__EatWhiteSpace subsys=engine_core
extern "C" DECOMP_NOINLINE void Buffer_EatWhiteSpace(Buffer* b)
{
    if (!(b->flags & 1) || b->error)
        return;
    while (CheckGet(b, 1))
    {
        int c = b->data[b->get - b->offset];
        if (c < 9)
            return;
        if (c > 13 && c != 32)
            return;
        ++b->get;
    }
}
