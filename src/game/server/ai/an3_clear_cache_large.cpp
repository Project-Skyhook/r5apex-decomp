// Server AI clear cache.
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
struct Cache
{
    Vector entries;
    byte reserved[32];
    Vector active;
    Vector pending;
};
}

// @decomp va=0x140efb380 symbol=ClearCache_140EFB380 status=cleaned name=ClearCache subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearCache_140EFB380(Cache* cache)
{
    cache->active.Purge();
    cache->pending.Purge();
    cache->entries.Purge();
    cache->pending.Shutdown();
    cache->active.Shutdown();
    cache->entries.Shutdown();
}
