// Source Engine: CDataCacheSection unlock, purge, size update, and discard helpers.

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Resource
{
    void* data;
    u64 size;
    u64 id;
    void* section;
};
struct Pool
{
    struct Methods
    {
        void (*enter)(Pool*);
        void* reserved;
        void (*leave)(Pool*);
    }* methods;
    u64 reserved;
    u64 bytes;
};
struct Manager
{
    void* methods;
    u8 pool[0xa8];
    s64 totalBytes, totalCount, lockedBytes, lockedCount;
};
struct Section
{
    struct Methods
    {
        void* reserved[5];
        void (*notify)(Section*, int, int);
    }* methods;
    Pool* pool;
    u64 totalBytes, totalCount, lockedBytes, lockedCount;
    u8 reserved[0x38];
    Manager* manager;
    u8 pad[0x10];
    void* lock;
};
}

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Resource* Lookup_1401F86A0(void*, u64);
extern "C" int Unlock_140471410(Pool*, u64);
extern "C" Resource* Lock_140471330(Pool*, u64);
extern "C" void EnsureCapacity_140471810(void*, u64);
extern "C" u64 First_1401F6C90(Section*);
extern "C" u64 Next_1401F6EF0(Section*, u64);
extern "C" bool Discard_1401F6FF0(Section*, u64, int);
extern "C" bool NotifyDiscard_1401F70B0(Section*, Resource*, int);
extern "C" int LockCount_1401F5EC0(Pool*, u64);
extern "C" void BreakLock_1404715D0(Pool*, u64);
extern "C" void Release_140471250(Pool*, u64);

static FORCEINLINE void Uncharge(Section* self, u64 bytes)
{
    self->lockedBytes -= bytes;
    --self->lockedCount;
    _InterlockedExchangeAdd64(&self->manager->lockedBytes, -s64(bytes));
    _InterlockedDecrement64(&self->manager->lockedCount);
}

// @decomp va=0x1401f6780 symbol=DataCacheSection_Unlock status=cleaned name=CDataCacheSection::Unlock subsys=engine_core
extern "C" DECOMP_NOINLINE int DataCacheSection_Unlock(Section* self, u64 h)
{
    int count = 0;
    if (h)
    {
        EnterCriticalSection(self->lock);
        u64 bytes = 0;
        count = Unlock_140471410(self->pool, h);
        if (!count)
            bytes = Lookup_1401F86A0(self->manager->pool, h)->size;
        LeaveCriticalSection(self->lock);

        if (bytes)
        {
            Uncharge(self, bytes);
            self->methods->notify(self, 0, 1);
        }
    }
    return count;
}

// @decomp va=0x1401f6ac0 symbol=DataCacheSection_Purge status=cleaned name=CDataCacheSection::Purge subsys=engine_core
extern "C" DECOMP_NOINLINE u64 DataCacheSection_Purge(Section* self, u64 requested)
{
    struct Guard
    {
        void* lock;
        Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
        ~Guard() { LeaveCriticalSection(lock); }
    } guard(self->lock);
    u64 freed = 0;
    for (u64 h = First_1401F6C90(self); h != 0xffffffffu && requested; )
    {
        u64 next = Next_1401F6EF0(self, h);
        u64 bytes = Lookup_1401F86A0(self->manager->pool, h)->size;
        if (Discard_1401F6FF0(self, h, 2))
        {
            freed += bytes;
            requested -= bytes < requested ? bytes : requested;
        }
        h = next;
    }
    return freed;
}

// @decomp va=0x1401f6bd0 symbol=DataCacheSection_UpdateSize status=cleaned name=CDataCacheSection::UpdateSize subsys=engine_core
extern "C" DECOMP_NOINLINE void DataCacheSection_UpdateSize(Section* self, u64 h, u64 bytes)
{
    Resource* resource = Lock_140471330(self->pool, h);
    if (!resource)
        return;
    u64 old = resource->size;
    if (old != bytes)
    {
        s64 delta = bytes - old;
        resource->size = bytes;
        if (delta > 0)
            EnsureCapacity_140471810(self->manager->pool, delta);

        Pool* pool = self->pool;
        pool->methods->enter(pool);
        pool->bytes += bytes - old;
        pool->methods->leave(pool);
        self->totalBytes += delta;
        self->lockedBytes += delta;
        _InterlockedExchangeAdd64(&self->manager->totalBytes, delta);
        _InterlockedExchangeAdd64(&self->manager->lockedBytes, delta);
    }
    Unlock_140471410(self->pool, h);
}

// @decomp va=0x1401f6ff0 symbol=Discard_1401F6FF0 status=cleaned name=CDataCacheSection::Discard subsys=engine_core
extern "C" DECOMP_NOINLINE bool Discard_1401F6FF0(Section* self, u64 h, int reason)
{
    Resource* resource = Lookup_1401F86A0(self->manager->pool, h);
    if (NotifyDiscard_1401F70B0(self, resource, reason))
    {
        if (LockCount_1401F5EC0(self->pool, h))
        {
            BreakLock_1404715D0(self->pool, h);
            Uncharge(self, resource->size);
        }
        resource->section = nullptr;
        Release_140471250(self->pool, h);
        return true;
    }
    return false;
}
