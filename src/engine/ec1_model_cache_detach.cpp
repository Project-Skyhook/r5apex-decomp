// Source Engine engine: CMDLCache::DetachModelCache implementation.
#include "tier0/platform.h"

namespace
{
struct ModelCache
{
    byte reserved[0x68];
    u8 flags;
};

struct CacheObserver
{
    struct Methods
    {
        void* reserved[78];
        void (*removeFirst)(CacheObserver*, void (*)());
        void* reserved4F;
        void (*removeSecond)(CacheObserver*, void (*)());
    }* methods;
};

extern "C" CacheObserver* g_CacheObserver_14D40B320;
extern "C" void ModelCallback_1401E3CD0();
extern "C" void ModelCallback_1401E3CE0();
}

// @decomp va=0x1401e5800 symbol=DetachModelCache_1401E5800 status=cleaned name=CMDLCache::DetachModelCache subsys=engine_core
extern "C" DECOMP_NOINLINE void DetachModelCache_1401E5800(ModelCache* cache)
{
    if (cache->flags & 2)
    {
        if (g_CacheObserver_14D40B320)
        {
            g_CacheObserver_14D40B320->methods->removeFirst(g_CacheObserver_14D40B320, ModelCallback_1401E3CD0);
            g_CacheObserver_14D40B320->methods->removeSecond(g_CacheObserver_14D40B320, ModelCallback_1401E3CE0);
        }
        cache->flags &= ~2;
    }
}

