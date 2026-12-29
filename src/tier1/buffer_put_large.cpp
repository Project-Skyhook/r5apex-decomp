// Source Engine tier1: Put implementation.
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
extern "C" void* Copy_14119E100(void*, const void*, size_t);

// @decomp va=0x14047ec90 symbol=Put_14047EC90 status=cleaned name=Put subsys=engine_core
extern "C" DECOMP_NOINLINE void Put_14047EC90(Buffer* b, const void* data, ptrdiff_t size)
{
    if (size && b->CheckPut(size))
    {
        ptrdiff_t position = static_cast<const volatile Buffer*>(b)->put - b->offset;
        Copy_14119E100(b->data + position, data, size);
        b->put += size;
        b->Terminate(b->put);
    }
}
