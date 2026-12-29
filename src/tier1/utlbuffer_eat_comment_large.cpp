// Source Engine tier1: EatComment implementation.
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

// @decomp va=0x14047dd40 symbol=EatComment_14047DD40 status=cleaned name=EatComment subsys=engine_core
extern "C" DECOMP_NOINLINE bool EatComment_14047DD40(Buffer* b)
{
    if (!(b->flags & 1) || b->error)
        return false;
    bool valid = CheckGet_14047E850(b, 2);
    b->error &= ~2;
    if (!valid)
        return false;
    const byte* text = b->data + (b->get - b->offset);
    if (!text || text[0] != '/' || text[1] != '/')
        return false;
    b->get += 2;
    byte c = ReadByte(b);
    while (!b->error && c != '\n')
        c = ReadByte(b);
    return true;
}
