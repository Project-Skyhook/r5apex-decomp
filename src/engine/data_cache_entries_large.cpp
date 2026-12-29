// Source Engine: CDataCacheSection lookup, removal, and flush operations under section lock.

#include "tier0/platform.h"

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
    u64 reserved, hits;
    u8 pad0[0x28];
    Manager* manager;
    u8 pad[0x10];
    void* lock;
};
}

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Resource* Lookup_1401F86A0(void*, u64);
extern "C" u64 First_1401F6C90(Section*);
extern "C" u64 Next_1401F6EF0(Section*, u64);
extern "C" bool Discard_1401F6FF0(Section*, u64, int);
extern "C" int LockCount_1401F5EC0(Pool*, u64);

extern "C" u64 FirstLocked_1401F6DC0(Section*);

namespace
{
struct Guard
{
    void* lock;
    Guard(void* p) : lock(p) { EnterCriticalSection(lock); }
    ~Guard() { LeaveCriticalSection(lock); }
};
}

// @decomp va=0x1401f6490 symbol=DataCacheSection_Find status=cleaned name=CDataCacheSection::Find subsys=engine_core
extern "C" DECOMP_NOINLINE u64 DataCacheSection_Find(Section* self, u64 id)
{
    Guard guard(self->lock);
    for (u64 h = First_1401F6C90(self); h != 0xffffffffu; h = Next_1401F6EF0(self, h))
    {
        if (Lookup_1401F86A0(self->manager->pool, h)->id == id)
        {
            ++self->hits;
            return h;
        }
    }
    for (u64 h = FirstLocked_1401F6DC0(self); h != 0xffffffffu; h = Next_1401F6EF0(self, h))
    {
        if (Lookup_1401F86A0(self->manager->pool, h)->id == id)
        {
            ++self->hits;
            return h;
        }
    }
    return 0;
}

// @decomp va=0x1401f6580 symbol=DataCacheSection_Remove status=cleaned name=CDataCacheSection::Remove subsys=engine_core
extern "C" DECOMP_NOINLINE int DataCacheSection_Remove(Section* self, u64 h, void** data, u64* bytes, bool notify)
{
    if (h)
    {
        if (LockCount_1401F5EC0(self->pool, h) > 0)
            return 2;

        Guard guard(self->lock);
        Resource* resource = Lookup_1401F86A0(self->manager->pool, h);
        if (resource)
        {
            if (data)
                *data = resource->data;
            if (bytes)
                *bytes = resource->size;
            Discard_1401F6FF0(self, h, notify ? 3 : 0);
            return 0;
        }
    }
    return 1;
}

// @decomp va=0x1401f6990 symbol=DataCacheSection_Flush status=cleaned name=CDataCacheSection::Flush subsys=engine_core
extern "C" DECOMP_NOINLINE u64 DataCacheSection_Flush(Section* self, bool unlockedOnly, bool notify)
{
    Guard guard(self->lock);
    int reason = notify ? 2 : 0;
    u64 freed = 0;
    for (u64 h = First_1401F6C90(self); h != 0xffffffffu; )
    {
        u64 next = Next_1401F6EF0(self, h);
        u64 bytes = Lookup_1401F86A0(self->manager->pool, h)->size;
        if (Discard_1401F6FF0(self, h, reason))
            freed += bytes;
        h = next;
    }
    if (!unlockedOnly)
    {
        for (u64 h = FirstLocked_1401F6DC0(self); h != 0xffffffffu; )
        {
            u64 next = Next_1401F6EF0(self, h);
            u64 bytes = Lookup_1401F86A0(self->manager->pool, h)->size;
            if (Discard_1401F6FF0(self, h, reason))
                freed += bytes;
            h = next;
        }
    }
    return freed;
}
