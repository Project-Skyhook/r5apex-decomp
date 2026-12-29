// Source Engine vphysics: CPhysicsCollision::vfunc_14 (VCollideUnload) implementation.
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


struct Solid
{
    virtual void Release(int) = 0;
};
struct VCollide
{
    u16 count : 15;
    u16 packed : 1;
    u16 descriptionSize;
    Solid** solids;
    char* description;
    void* userData;
};
static FORCEINLINE void Free(void* p)
{
    auto mem = Memory();
    mem->methods->Free(mem, p);
}
}

// @decomp va=0x14058d0e0 symbol=VCollideUnload_14058D0E0 status=cleaned name=CPhysicsCollision::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void VCollideUnload_14058D0E0(void*, VCollide* data)
{
    if (data->userData)
    {
        auto mem = Memory();
        mem->methods->Free(mem, data->userData);
    }
    data->userData = nullptr;
    if (data->solids)
    {
        for (int i = 0; i < data->count; ++i)
            if (data->solids[i])
                data->solids[i]->Release(1);
        Free(data->solids);
    }
    Free(data->description);
    memset(data, 0, sizeof(*data));
}
