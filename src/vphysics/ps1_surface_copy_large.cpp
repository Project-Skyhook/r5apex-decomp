// Source Engine vphysics: CopySurface implementation.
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
    }* methods;
};
struct Surface
{
    byte reserved[0x24];
    int index;
};
struct Shape
{
    void* methods;
    Surface* surface;
    Surface* original;
    byte state[0x20];
    float scale[3];
    byte settings[12];
    void* cache;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Setup_14058AEB0(Shape*);
}

// @decomp va=0x14058afe0 symbol=CopySurface_14058AFE0 status=cleaned name=CopySurface subsys=physics
extern "C" DECOMP_NOINLINE void CopySurface_14058AFE0(Shape* shape, const void* src, unsigned length, int index)
{
    unsigned size = length + 32;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    void* allocation = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
    *static_cast<u32*>(allocation) = 0x65981234;
    auto surface = reinterpret_cast<Surface*>((uintptr_t(allocation) + 31) & ~uintptr_t(15));
    reinterpret_cast<void**>(surface)[-1] = allocation;
    shape->surface = surface;
    shape->original = surface;
    memcpy(surface, src, length);
    shape->surface->index = index;
    shape->scale[0] = 1.0f;
    shape->scale[1] = 1.0f;
    shape->scale[2] = 1.0f;
    Setup_14058AEB0(shape);
    shape->cache = nullptr;
}
