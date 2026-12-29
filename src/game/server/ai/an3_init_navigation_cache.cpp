// Server AI init navigation cache.
#include "tier0/platform.h"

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
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* data;
};
struct NavigationCache
{
    Storage* storage;
    byte entries[0x640];
};
extern "C" Storage* InitNavigationStorage_140C95FA0(void*);
extern "C" void InitNavigationStorageData_1401B4DE0(void*);
extern "C" void* ClearNavigationData_14119FFD0(void*, int, size_t);
}

// @decomp va=0x140f0d4a0 symbol=InitNavigationCache_140F0D4A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NavigationCache* InitNavigationCache_140F0D4A0(NavigationCache* cache)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_pMemAlloc_14D40B538->methods->Alloc(g_pMemAlloc_14D40B538, sizeof(Storage));
    Storage* storage = memory ? InitNavigationStorage_140C95FA0(memory) : nullptr;
    cache->storage = storage;
    InitNavigationStorageData_1401B4DE0(storage->data);
    ClearNavigationData_14119FFD0(cache->entries, 0, sizeof(cache->entries));
    return cache;
}
