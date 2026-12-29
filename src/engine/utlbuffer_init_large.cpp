// Source Engine: Initializes a CUtlBuffer instance with sizing and mode flags.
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

    unsigned swap : 1;
    unsigned bigEndian : 1;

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
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

// @decomp va=0x14047dab0 symbol=InitBuffer_14047DAB0 status=cleaned name=CUtlBuffer_Init subsys=engine_core
extern "C" DECOMP_NOINLINE Buffer* InitBuffer_14047DAB0(Buffer* b, ptrdiff_t, ptrdiff_t size, int flags)
{
    b->data = nullptr;
    b->capacity = size;
    b->grow = 0;
    if (size)
        b->data = static_cast<byte*>(Memory()->Alloc(size));
    b->error = 0;
    _ReadWriteBarrier();
    b->swap = false;
    b->bigEndian = false;
    b->get = 0;
    b->put = 0;
    b->tabs = 0;
    b->offset = 0;
    b->flags = byte(flags);
    if (size && !(flags & 8))
    {
        b->maxPut = -1;
        b->Terminate(0);
    }
    else
        b->maxPut = 0;
    b->getOverflow = GetOverflow_1401F9930;
    b->putOverflow = PutOverflow_14047F000;
    return b;
}
