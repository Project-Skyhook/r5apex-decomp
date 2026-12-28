#pragma once
#include "tier0/platform.h"

struct EntityAllocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" EntityAllocator* CreateAllocator_140462930();
extern "C" EntityAllocator* g_entityAllocator; // 0x14d40b538
extern "C" void FreeSized_1401B3280(void*, size_t);

static FORCEINLINE void FreeFromAllocator(void* block)
{
    if (!g_entityAllocator)
        g_entityAllocator = CreateAllocator_140462930();
    g_entityAllocator->Free(block);
}

static FORCEINLINE void FreeEntity(void* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
            FreeFromAllocator(self);
        else
            FreeSized_1401B3280(self, size);
    }
}
