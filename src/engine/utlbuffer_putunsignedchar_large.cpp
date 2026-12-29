// Source Engine: Appends an unsigned byte value to a CUtlBuffer stream.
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

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
extern "C" void BufferPrintf_14047EEA0(Buffer*, const char*, ...);

// @decomp va=0x14046eb20 symbol=PutUnsignedChar_14046EB20 status=cleaned name=CUtlBuffer_PutUnsignedChar subsys=engine_core
extern "C" DECOMP_NOINLINE void PutUnsignedChar_14046EB20(Buffer* b, byte value)
{
    if (!(b->flags & 1))
    {
        if (b->CheckPut(1))
        {
            b->data[b->put - b->offset] = value;
            ++b->put;
            b->Terminate(b->put);
        }
    }
    else
        BufferPrintf_14047EEA0(b, "%hu", value);
}
