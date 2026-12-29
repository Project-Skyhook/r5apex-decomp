// Source Engine engine: CMDLCache__FindCachedMDL implementation.
#include "tier0/platform.h"

namespace
{
struct ModelRef
{
    byte pad[0x870];
    void* cache;
    ModelRef* prev;
    ModelRef* next;
    u16 handle;
};
struct Entry
{
    byte pad[0x14];
    u16 handle;
    byte reserved[0x42];
    ModelRef* first;
    byte pad60[0x20];
    byte lock[0x18];
};
extern "C" void Lock_1401E2FB0(void*);
extern "C" void Unlock_1401E30A0(void*);
struct Guard
{
    void* lock;
    explicit Guard(void* p) : lock(p) { Lock_1401E2FB0(lock); }
    ~Guard() { Unlock_1401E30A0(lock); }
};
}

// @decomp va=0x1401e7670 symbol=FindCachedMDL_1401E7670 status=cleaned name=CMDLCache__FindCachedMDL subsys=engine_core
extern "C" DECOMP_NOINLINE void FindCachedMDL_1401E7670(void* cache, Entry* entry, ModelRef* ref)
{
    if (!ref)
        return;
    Guard guard(entry->lock);
    ref->next = entry->first;
    if (entry->first)
        entry->first->prev = ref;
    entry->first = ref;
    ref->cache = cache;
    ref->handle = entry->handle;
}
