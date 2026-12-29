// Server destroy simulation owner.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
struct SimulationOwner
{
    void* methods;
    byte reserved[0x66c8];
    Vector vectors[2];
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void DestroyBase_140EB8230(void*);
}

// @decomp va=0x140d85af0 symbol=DestroySimulationOwner_140D85AF0 status=cleaned name=DestroySimulationOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySimulationOwner_140D85AF0(SimulationOwner* self)
{
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0x6718);
    self->vectors[1].Shutdown();
    self->vectors[0].Shutdown();
    DeleteCriticalSection(reinterpret_cast<byte*>(self) + 0x6680);
    DestroyBase_140EB8230(self);
}
