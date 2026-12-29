#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyClientLeafSystem.
// ---------------------------------------------------------------------------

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
struct Storage
{
    void* items;
    s64 capacity;
    s64 growth;
    int count;
};
struct LeafSystem
{
    void** methods;
    Storage mainStorage;
    byte reserved28[0x126c48 - 0x28];
    byte pairList[0x12acd0 - 0x126c48];
    Storage entryStorage;
    byte reserved12ACF0[0x12ad18 - 0x12acf0];
    Storage pendingStorage;
    byte pool[12];
    int outstandingBlocks;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void (*g_Report_14D40E7E8)(const char*, ...);
extern "C" void PurgePool_140479530(void*);
extern "C" void PurgePairList_1405C6AB0(void*);
extern "C" void DestroyClientGameSystem_14083B410(void*);
extern "C" void* g_LeafSystemVTable_1413DD418[];
extern "C" void* g_ClientFrameSystemVTable_1413DB128[];
extern "C" void* g_ClientGameSystemVTable_1413EA028[];

FORCEINLINE void PurgeStorage(Storage& storage)
{
    void* items = storage.items;
    if (items)
    {
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            items = storage.items;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, items);
        storage.items = nullptr;
    }
    storage.capacity = 0;
}

FORCEINLINE void DestroyStorage(Storage& storage)
{
    storage.count = 0;
    if (storage.growth >= 0)
    {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (storage.growth >= 0)
            PurgeStorage(storage);
    }
}
}

// @decomp va=0x1405c6bb0 symbol=DestroyClientLeafSystem_1405C6BB0 status=cleaned name=DestroyClientLeafSystem subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientLeafSystem_1405C6BB0(LeafSystem* leafSystem)
{
    leafSystem->methods = g_LeafSystemVTable_1413DD418;
    _ReadWriteBarrier();
    if (leafSystem->outstandingBlocks > 0 && g_Report_14D40E7E8)
        g_Report_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", leafSystem->outstandingBlocks);
    PurgePool_140479530(leafSystem->pool);
    DestroyStorage(leafSystem->pendingStorage);
    DestroyStorage(leafSystem->entryStorage);
    PurgePairList_1405C6AB0(leafSystem->pairList);
    DestroyStorage(leafSystem->mainStorage);
    leafSystem->methods = g_ClientFrameSystemVTable_1413DB128;
    DestroyClientGameSystem_14083B410(leafSystem);
    leafSystem->methods = g_ClientGameSystemVTable_1413EA028;
    DestroyClientGameSystem_14083B410(leafSystem);
}
