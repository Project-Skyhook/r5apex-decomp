// Engine MDL cache: iterates cached model entries under the cache critical section.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ModelCache
{
    byte reserved[0x68];
    u8 flags;
    struct Entry
    {
        byte reserved[0x10];
        void* item;
    }** entries;
    byte padding[0x10];
    int count;
    byte reserved8C[0x24];
    void (*visit)(void*);
};

extern "C" void* g_ModelCacheLock_14172E0C8;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x1401e5090 symbol=VisitModelCache_1401E5090 status=cleaned name=CMDLCache::VisitModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitModelCache_1401E5090(ModelCache* cache)
{
    EnterCriticalSection(&g_ModelCacheLock_14172E0C8);
    const auto visit = cache->visit;
    for (int i = 0; i < cache->count; ++i)
        visit(cache->entries[i]->item);
    LeaveCriticalSection(&g_ModelCacheLock_14172E0C8);
}


