#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CPixelVisibilitySystem::LevelShutdownPostEntity.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct List
{
    void* data;
    s64 capacity, growSize;
    byte nodes[0x38];
    u64 head;
    void* elements;
};
struct VisibilitySystem
{
    List queries;
    List sets;
    int frame;
    u16 current;
    bool reserved[2];
    bool shuttingDown;
};

extern "C" VisibilitySystem g_Visibility_1422B7DC0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* Create_140462930();
extern "C" void Finish_1406498C0(bool);
extern "C" void ClearQueries_1406B3790(List*);
extern "C" void ClearSets_1406B38B0(List*);
extern "C" void Reset_1406B3840(void*);

static FORCEINLINE void Purge(List& list)
{
    Reset_1406B3840(list.nodes);
    if (list.growSize >= 0)
    {
        if (list.data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, list.data);
            list.data = nullptr;
        }
        list.capacity = 0;
    }
    Reset_1406B3840(list.nodes);
    list.elements = list.data;
    list.head = 0xffff;
}
}

// @decomp va=0x14064a550 symbol=LevelShutdownPostEntity_14064A550 status=cleaned name=CPixelVisibilitySystem::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void LevelShutdownPostEntity_14064A550()
{
    VisibilitySystem& system = g_Visibility_1422B7DC0;
    system.shuttingDown = true;
    Finish_1406498C0(true);
    ClearQueries_1406B3790(&system.queries);
    Purge(system.queries);
    ClearSets_1406B38B0(&system.sets);
    Purge(system.sets);
    system.frame = -1;
    system.current = 0xffff;
}
