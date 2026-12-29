// Rendering: releases post-processing state and frees its allocation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_Methods_14135B710[];
extern "C" void* g_Methods_14135A940[];
extern "C" void* g_Methods_14136BB38[];

struct State
{
    byte reserved[0x24];
    u16 flags;
    byte pad[18];
    volatile u64 modes;
    const char* pixel;
    const char* vertex;
    byte padding[32];
    int index;
    int mask;
};
}

// @decomp va=0x1403cabd0 symbol=ReleaseState_1403CABD0 status=cleaned name=ReleaseState subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseState_1403CABD0(void** __restrict self)
{
    self[13] = g_Methods_14135B710;
    self[14] = g_Methods_14135A940;
    self[0] = g_Methods_14136BB38;
    if (self[6])
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(self[6]);
        self[6] = nullptr;
    }
}
