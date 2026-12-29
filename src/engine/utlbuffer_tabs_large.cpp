// Source Engine: Emits tab indentation characters into a CUtlBuffer stream.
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

static FORCEINLINE void PutChar(Buffer* b, byte value)
{
    if (b->CheckPut(1))
    {
        b->data[b->put - b->offset] = value;
        ++b->put;
        b->Terminate(b->put);
    }
}

// @decomp va=0x1401c7e70 symbol=Tabs_1401C7E70 status=cleaned name=CUtlBuffer_PutTabs subsys=engine_core
extern "C" DECOMP_NOINLINE void Tabs_1401C7E70(Buffer* b)
{
    int tabs = (b->flags & 16) ? 0 : b->tabs;
    while (--tabs >= 0)
        PutChar(b, '\t');
}
