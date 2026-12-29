// Source Engine tier1: GetString implementation.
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

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos >= b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekStringLength_14047DF70(Buffer*);
extern "C" void Get_14047DC40(Buffer*, void*, ptrdiff_t);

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

extern "C" void EatWhitespace_14047DCA0(Buffer*);

// @decomp va=0x14047e300 symbol=GetString_14047E300 status=cleaned name=GetString subsys=engine_core
extern "C" DECOMP_NOINLINE void GetString_14047E300(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    if (!capacity)
        capacity = INTPTR_MAX;
    ptrdiff_t n = PeekStringLength_14047DF70(b);
    if (b->flags & 1)
        EatWhitespace_14047DCA0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
        return;
    }
    if (n <= capacity)
    {
        Get_14047DC40(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        Get_14047DC40(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
    if (!(b->flags & 1) && CheckGet(b, 1))
        ++b->get;
}
