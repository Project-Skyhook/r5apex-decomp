// Source Engine: Appends a single byte character to a CUtlBuffer stream.
#include <intrin.h>
#include "tier0/platform.h"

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

// @decomp va=0x1401c8240 symbol=PutChar_1401C8240 status=cleaned name=CUtlBuffer_PutChar subsys=engine_core
extern "C" DECOMP_NOINLINE void PutChar_1401C8240(Buffer* b, byte value)
{
    if (b->CheckPut(1))
    {
        auto base = reinterpret_cast<size_t>(static_cast<const volatile Buffer*>(b)->data) - b->offset;
        auto position = b->put;
        *reinterpret_cast<byte*>(base + position) = value;
        ++b->put;
        b->Terminate(b->put);
    }
}
