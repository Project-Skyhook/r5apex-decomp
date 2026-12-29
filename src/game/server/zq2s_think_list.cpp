#include <intrin.h>
// @decomp-flags /volatile:iso
#include "tier0/platform.h"

namespace
{
struct ThinkContext { byte pad[0x18]; int tick; int reserved; };
struct Entity
{
    void* methods;
    unsigned handle;
    byte pad[0x98 - 12];
    ThinkContext* contexts;
    byte gap[16];
    int count;
    byte gap2[16];
    int tick;
    byte gap3[0x230 - 0xc8];
    unsigned flags;
};
struct Entry { u16 index; int tick; };
struct List
{
    Entry* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
struct Manager
{
    void* methods;
    u16 indices[0x10000];
    List list;
};
extern Manager manager_1423A8840;
extern void Remove_140D369B0(Manager*, int);

static DECOMP_NOINLINE int EarliestThink_140B5D060(Entity* entity)
{
    int next = entity->tick >= 0 ? entity->tick : -1;
    for (int i = 0; i < entity->count; ++i)
    {
        int tick = entity->contexts[i].tick;
        if (tick >= 0 && (tick < next || next == -1))
            next = tick;
    }
    return next;
}

struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(List& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<Entry*>(Memory()->Realloc(list.entries, list.capacity * sizeof(Entry)));
    else
    {
        size_t bytes = list.capacity * sizeof(Entry);
        list.entries = static_cast<Entry*>(Memory()->Alloc(bytes));
    }
}

}

// @decomp va=0x140d36a30 symbol=UpdateThinkList_140D36A30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateThinkList_140D36A30(Manager*, Entity* entity)
{
    if (*reinterpret_cast<byte*>(&entity->flags) & 1 || entity->handle == 0xffffffff)
        return;
    int index = entity->handle & 65535;
    Manager& manager = manager_1423A8840;
    u32 active;
    _addcarry_u32(0, entity->flags >> 23, 0, &active);
    if ((entity->flags & 0xc00000) == 0xc00000)
    {
        Remove_140D369B0(&manager, index);
        return;
    }
    List& list = manager.list;
    if (manager.indices[unsigned(index)] == 0xffff)
    {
        int current = list.count;
        s64 extra = current + 1 - list.capacity;
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        manager.indices[index] = u16(current);
        list.entries[manager.indices[index]].index = u16(index);
        list.entries[manager.indices[index]].tick = 0;
        if (u8(entity->flags >> 23) & 1)
            list.entries[manager.indices[index]].tick = EarliestThink_140B5D060(entity);
    }
    else
    {
        u64 position;
        _addcarry_u64(0, manager.indices[unsigned(index)], 0, &position);
        if (u8(active) & 1)
            list.entries[position].tick = EarliestThink_140B5D060(entity);
        else
            list.entries[position].tick = 0;
    }
}
