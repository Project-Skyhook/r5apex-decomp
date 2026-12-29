// Source Engine: Releases allocated convex hull buffers in combat geometry state.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Convex
{
    byte pad[0x2EB0];
    void* planes;
    void* points;
    int pointCount;
    void* polygons;
    int polygonCount;
    void* edges;
    int edgeCount;
};

static FORCEINLINE void Release(void*& data)
{
    if (void* memory = data)
    {
        GetAllocator()->Free(memory);
        data = nullptr;
    }
}
}

// @decomp va=0x140a8f2d0 symbol=CombatConvex_Clear_140A8F2D0 status=cleaned name=CombatConvex_Clear subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatConvex_Clear_140A8F2D0(Convex* self)
{
    Release(self->planes);
    Release(self->points);
    if (auto polygons = self->polygons)
    {
        GetAllocator()->Free(polygons);
        self->polygons = nullptr;
        self->edges = nullptr;
    }
    self->pointCount = 0;
    self->polygonCount = 0;
    self->edgeCount = 0;
}
