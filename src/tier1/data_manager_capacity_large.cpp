// Source Engine tier1: EnsureCapacity implementation.
#include "tier0/platform.h"

namespace DataManager
{
struct Resource
{
    u16 locks, serial;
    void* store;
    u16 prev, next;
};

struct ListInfo
{
    u16 head, tail, count, prev, next;
};

struct Lists
{
    Resource* entries;
    byte pad[16];
    ListInfo* info;
    byte reserved[0x34];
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

extern "C" int g_SizeWarnings_1696CC5D4;

static FORCEINLINE void* GetForFreeByIndex_140471940(Manager* m, u16 i)
{
    if (i != 0xffff)
    {
        Resource& entry = m->lists.entries[i];
        size_t bytes = m->GetRealSize(entry.store);
        size_t used = m->used;
        if (bytes > used)
        {
            if (g_SizeWarnings_1696CC5D4 < 1)
                ++g_SizeWarnings_1696CC5D4;
            bytes = used;
        }
        m->used = used - bytes;
        void* store = entry.store;
        ++entry.serial;
        entry.store = nullptr;
        LinkBefore_140481700(&m->lists, m->freeList, 0xffff, i);
        return store;
    }
    return nullptr;
}

// @decomp va=0x140471810 symbol=EnsureCapacity_140471810 status=cleaned name=EnsureCapacity subsys=engine_core
extern "C" DECOMP_NOINLINE size_t EnsureCapacity_140471810(Manager* m, size_t requested)
{
    size_t initial = m->used;
    while (m->used > m->target || m->target - m->used < requested)
    {
        m->Lock();
        int i = m->lists.info[m->lru].head;
        if (i == 0xffff)
        {
            m->Unlock();
            break;
        }
        Unlink_140480F00(&m->lists, m->lru, i);
        void* store = GetForFreeByIndex_140471940(m, i);
        m->Unlock();
        m->DestroyResourceStorage(store);
    }
    return initial - m->used;
}
