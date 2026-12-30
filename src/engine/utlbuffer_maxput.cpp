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
    void* readOverflow;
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
