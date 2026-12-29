// Server destroy senses.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* CreateGlobalMemAlloc();
static Allocator* g_pMemAlloc;
extern "C" byte g_SensesTable_141510548[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

struct Vector
{
    void* data;
    s64 capacity;
    s64 growSize;
    int count;

    FORCEINLINE void ReleaseStorage()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        ReleaseStorage();
        ReleaseStorage();
    }
};
struct Senses
{
    void* methods;
    byte reserved[0x450];
    Vector sightProgress;
    Vector seenHighPriority;
    Vector seenNPCs;
    Vector seenMisc;
    Vector teamSpotted;
    byte state[0x40];
    byte mutex[40];
};
}

// @decomp va=0x140ca0ef0 symbol=DestroySenses_140CA0EF0 status=cleaned name=DestroySenses subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySenses_140CA0EF0(Senses* self)
{
    DeleteCriticalSection(self->mutex);
    self->teamSpotted.Destroy();
    self->seenMisc.Destroy();
    self->seenNPCs.Destroy();
    self->seenHighPriority.Destroy();
    self->sightProgress.Destroy();
    self->methods = g_SensesTable_141510548;
}
