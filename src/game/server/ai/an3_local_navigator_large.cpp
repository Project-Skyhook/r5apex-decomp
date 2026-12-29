// Server AI CAI_LocalNavigator helper: destroy local navigator.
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
    byte reserved[64];
    Vector active;
    Vector pending;
};
struct LocalNavigator
{
    const void* methods;
    void* owner;
    const void* secondary;
    byte pad[0xf0];
    Cache* cache;
    byte reserved[8];
};
extern "C" byte g_navMethods_141593148[];
extern "C" byte g_secondary_141595A78[];
extern "C" byte g_baseMethods_141510548[];
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void FreeSized_1401B3280(void*, size_t);
}

// @decomp va=0x140effba0 symbol=DestroyLocalNavigator_140EFFBA0 status=cleaned name=CAI_LocalNavigator::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE LocalNavigator* DestroyLocalNavigator_140EFFBA0(LocalNavigator* nav, unsigned flags)
{
    nav->methods = g_navMethods_141593148;
    nav->secondary = g_secondary_141595A78;
    Cache* cache = nav->cache;
    if (cache)
    {
        cache->pending.Shutdown();
        cache->active.Shutdown();
        Delete_14117FCF0(cache, sizeof(Cache));
    }
    nav->methods = g_baseMethods_141510548;
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, nav);
        }
        else
            FreeSized_1401B3280(nav, sizeof(LocalNavigator));
    }
    return nav;
}
