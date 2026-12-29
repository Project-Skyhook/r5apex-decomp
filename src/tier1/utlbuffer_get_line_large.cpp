// Source Engine tier1: GetLine implementation.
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
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos + 1 <= b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);
extern "C" void Get_14047DC40(Buffer*, void*, ptrdiff_t);

// @decomp va=0x14047e440 symbol=GetLine_14047E440 status=cleaned name=GetLine subsys=engine_core
extern "C" DECOMP_NOINLINE void GetLine_14047E440(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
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
}
