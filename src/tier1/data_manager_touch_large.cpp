// Source Engine tier1: GetResource_NoLock implementation.
#include "tier0/platform.h"

namespace DataManager
{
struct Resource
{
    u16 locks, serial;
    void* store;
    u16 prev, next;
};

struct Lists
{
    Resource* entries;
    byte reserved[0x4c];
    int count;
    byte tail[8];

    FORCEINLINE bool Valid(u16 i) const
    {
        return i < count && (entries[i].prev != i || entries[i].next == i);
    }
};

struct Manager
{
    virtual void Lock() = 0;
    virtual bool TryLock() = 0;
    virtual void Unlock() = 0;
    virtual ~Manager() = default;
    virtual void DestroyResourceStorage(void*) = 0;
    virtual size_t GetRealSize(void*) = 0;
    size_t target, used;
    Lists lists;
    u16 lru, locked, freeList;

    FORCEINLINE u16 FromHandle(size_t handle) const
    {
        u16 serial = u16(unsigned(handle) >> 16);
        u16 i = u16(handle) - 1;
        if (lists.Valid(i) && lists.entries[i].serial == serial)
            return i;
        return 0xffff;
    }
};

struct Guard
{
    Manager* manager;
    explicit Guard(Manager* m) : manager(m) { m->Lock(); }
    ~Guard() { manager->Unlock(); }
};

extern "C" void Unlink_140480F00(Lists*, u16, u16);
extern "C" void LinkBefore_140481700(Lists*, u16, u16, u16);
}
using namespace DataManager;

static FORCEINLINE void TouchByIndex(Manager* m, u16 i)
{
    if (i != 0xffff && !m->lists.entries[i].locks)
    {
        Unlink_140480F00(&m->lists, m->lru, i);
        LinkBefore_140481700(&m->lists, m->lru, 0xffff, i);
    }
}

// @decomp va=0x140471500 symbol=GetResource_NoLock_140471500 status=cleaned name=GetResource_NoLock subsys=engine_core
extern "C" DECOMP_NOINLINE void* GetResource_NoLock_140471500(Manager* m, size_t handle)
{
    Guard guard(m);
    u16 i = m->FromHandle(handle);
    if (i == 0xffff)
        return nullptr;
    TouchByIndex(m, i);
    return m->lists.entries[i].store;
}
