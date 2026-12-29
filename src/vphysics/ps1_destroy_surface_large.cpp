// Source Engine vphysics: DestroySurface implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void FreeAligned(void* address)
{
    void* allocation = static_cast<void**>(address)[-1];
    Memory();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, allocation);
}

struct Ledge
{
    byte state[0x1c];
    u32 size;
};
struct Part
{
    void* source;
    Ledge* ledge;
};
struct Array
{
    Part* base;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
        Purge();
    }
};
struct Cache
{
    byte state[0x20];
    Array parts;
    uintptr_t data;
};
struct Surface
{
    void** methods;
    void* surface;
    void* original;
    Array parts;
    float scale[3];
    void* extra;
    Cache* cache;
};
struct Counter
{
    struct Methods
    {
        void* slots[16];
        void (*Set)(Counter*, int);
    }* methods;
    byte state[0x64];
    int value;
};
extern "C" Counter* g_MemoryUsage_141F0E678;
extern "C" void* g_SurfaceMethods_1413A9398[];
extern "C" void* g_BaseMethods_1413A9330[];
}

// @decomp va=0x14058b0e0 symbol=DestroySurface_14058B0E0 status=cleaned name=DestroySurface subsys=physics
extern "C" DECOMP_NOINLINE void DestroySurface_14058B0E0(Surface* self)
{
    self->methods = g_SurfaceMethods_1413A9398;
    FreeAligned(self->surface);
    if (self->extra)
    {
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->extra);
    }
    for (int i = 0; i < self->parts.count; ++i)
    {
        Ledge* ledge = self->parts.base[i].ledge;
        Counter* usage = g_MemoryUsage_141F0E678;
        usage->methods->Set(usage, usage->value - (ledge->size >> 8));
        FreeAligned(ledge);
    }
    Cache* cache = self->cache;
    if (cache)
    {
        if (cache->data)
            FreeAligned(reinterpret_cast<void*>(cache->data & ~uintptr_t(7)));
        cache->parts.Clear();
        FreeAligned(reinterpret_cast<void*>(uintptr_t(cache) & ~uintptr_t(7)));
    }
    self->parts.Clear();
    self->methods = g_BaseMethods_1413A9330;
}
