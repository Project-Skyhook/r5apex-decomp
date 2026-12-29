// @decomp-flags /EHsc /fp:precise

#include "tier0/platform.h"

struct IMemAllocS2Full
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void* Realloc(void* p, u64 sz); // +0x18
    virtual void V04();
    virtual void Free(void* p);             // +0x28
};

extern "C" IMemAllocS2Full* g_pMemAlloc;
extern "C" IMemAllocS2Full* CreateGlobalMemAlloc();
extern void* g_CacheMemory_165DB2540;
extern u64 g_CacheCapacity_165DB2548;
extern s64 g_CacheGrowth_165DB2550;

// @decomp va=0x140F6EA10 symbol=FreeShapeCache_140F6EA10 status=cleaned name=sub_140F6EA10 subsys=particles
extern "C" DECOMP_NOINLINE void FreeShapeCache_140F6EA10()
{
    if (g_CacheGrowth_165DB2550 >= 0)
    {
        void* p = g_CacheMemory_165DB2540;
        if (p)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(p);
            g_CacheMemory_165DB2540 = nullptr;
        }
        g_CacheCapacity_165DB2548 = 0;
    }
}
