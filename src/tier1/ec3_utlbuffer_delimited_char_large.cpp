// Source Engine tier1: GetDelimitedChar implementation.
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

extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);

static FORCEINLINE byte ReadByte(Buffer* b)
{
    if (CheckGet(b, 1))
    {
        byte c = b->data[b->get - b->offset];
        ++b->get;
        return c;
    }
    return 0;
}

namespace
{
struct Conversion
{
    virtual char FindConversion(const char*, ptrdiff_t*) = 0;
    char escape;
    byte reserved[31];
    ptrdiff_t maxLength;
};
}

static FORCEINLINE bool CheckPeek(Buffer* b, ptrdiff_t& size)
{
    if (b->get >= b->maxPut)
        return false;
    if (b->get + size > b->maxPut)
        size = b->maxPut - b->get;
    if (!(b->error & 2))
    {
        CheckGet_14047E850(b, size);
        b->error &= ~2;
    }
    ptrdiff_t available = b->maxPut - b->get;
    if (available < size)
        size = available;
    return size != 0;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t delta)
{
    b->get += delta;
    if (b->get > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (b->get < b->offset || b->get >= b->offset + b->capacity)
        b->getOverflow(b, -1);
}

// @decomp va=0x14047e520 symbol=GetDelimitedChar_14047E520 status=cleaned name=GetDelimitedChar subsys=engine_core
extern "C" DECOMP_NOINLINE char GetDelimitedChar_14047E520(Buffer* b, Conversion* conversion)
{
    char c = ReadByte(b);
    if (c == conversion->escape)
    {
        ptrdiff_t size = conversion->maxLength;
        if (!CheckPeek(b, size))
            return 0;
        u64 index;
        _subborrow_u64(0, b->get, b->offset, &index);
        u64 addr;
        _addcarry_u64(0, index, uintptr_t(b->data), &addr);
        const char* p = reinterpret_cast<const char*>(addr);
        c = conversion->FindConversion(p, &size);
        Skip(b, size);
    }
    return c;
}
