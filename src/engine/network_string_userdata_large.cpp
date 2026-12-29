// Source Engine: Updates user-data payload bytes and tick stamp on a network string entry.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    return g_allocator_14D40B538;
}

struct StringUserData
{
    void* data;
    int length;
    int tick;
};
}

// @decomp va=0x14025ee70 symbol=SetStringUserData_14025EE70 status=cleaned name=SetStringUserData subsys=engine_core
extern "C" DECOMP_NOINLINE bool SetStringUserData_14025EE70(StringUserData* self, int tick, int length, const void* data)
{
    void* old = self->data;
    if (!data && !old)
        return false;
    if (old)
    {
        if (length == self->length && memcmp(old, data, length) == 0)
            return false;
        GetAllocator()->free(old);
    }

    self->length = length;
    if (length > 0)
    {
        self->data = GetAllocator()->alloc(length);
        memcpy(self->data, data, length);
    }
    else
        self->data = nullptr;
    self->tick = tick;
    return true;
}
