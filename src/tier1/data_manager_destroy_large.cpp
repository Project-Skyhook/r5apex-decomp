// Source Engine tier1: DestroyResource implementation.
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

extern "C" int BreakLock_1404715D0(Manager*, size_t);
extern "C" void* GetForFreeByIndex_140471940(Manager*, u16);

// @decomp va=0x140471250 symbol=DestroyResource_140471250 status=cleaned name=DestroyResource subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyResource_140471250(Manager* m, size_t handle)
{
    m->Lock();
    u16 i = m->FromHandle(handle);
    if (!m->lists.Valid(i))
    {
        m->Unlock();
        return;
    }
    if (m->lists.entries[i].locks)
        BreakLock_1404715D0(m, handle);
    Unlink_140480F00(&m->lists, m->lru, i);
    void* store = GetForFreeByIndex_140471940(m, i);
    m->Unlock();
    m->DestroyResourceStorage(store);
}
