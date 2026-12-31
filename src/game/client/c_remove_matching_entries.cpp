// Source Engine client_entities: Removes matching entries from a locked entity list.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct GlobalTime
{
    byte pad[8];
    int tickCount;      // 0x08
};

struct NameHolder
{
    byte pad0[0x1e8];
    const char* name;   // 0x1e8
    byte pad1f0[0x10];
    const char* flag;   // 0x200
};

struct Entry
{
    byte pad0[0x98];
    NameHolder* info;   // 0x98
    byte padA0[0x700];
    byte flags;         // 0x7a0
    byte pad7a1[0x0f];
    int listIndex;      // 0x7b0
};

struct ItemSlot
{
    byte pad0[0x20];
    Entry* entry;       // 0x20
};

static_assert(sizeof(ItemSlot) == 0x28, "ItemSlot size");

struct ItemList
{
    ItemSlot* items;    // 0x00
    int allocCount;     // 0x08
    int flags;          // 0x0c
    void* pad10;
    int count;          // 0x18
};

struct Manager
{
    byte pad0[0x10];
    ItemList list;      // 0x10
    int lastTick;       // 0x30
};

extern "C" byte g_Lock_16432BFC8[];
extern "C" void (*EnterCriticalSection_1412969C0)(void*);
extern "C" void (*LeaveCriticalSection_1412969B0)(void*);
extern "C" GlobalTime* g_GlobalTime_14171F448;
extern "C" const char g_Empty_141324120[];
extern "C" int StrCmp_140466D30(const char* a, const char* b);
extern "C" void RemoveAt_14090D200(ItemList* list, int index);
extern "C" void ReleaseEntry_140B18DF0(Entry* entry, int a2, bool isCurrentTick, int a4, bool a5);
}

// @decomp va=0x140904b30 symbol=RemoveMatchingEntries_140904B30 status=cleaned name=sub_140904b30 subsys=client_entities
extern "C" DECOMP_NOINLINE int RemoveMatchingEntries_140904B30(Manager* self, const char* targetName)
{
    int removed = 0;
    EnterCriticalSection_1412969C0(g_Lock_16432BFC8);

    int lastTick = self->lastTick;
    int curTick = g_GlobalTime_14171F448->tickCount;
    bool isCurrent = (lastTick == curTick);

    for (int i = self->list.count - 1; i >= 0; --i)
    {
        Entry* entry = PointerOps::ThroughCarry(self->list.items[i].entry);
        if (entry->flags & 0x20)
            continue;

        const char* name = g_Empty_141324120;
        if (entry->info->flag != nullptr)
            name = entry->info->name;
        if (StrCmp_140466D30(name, targetName) != 0)
            continue;

        ++removed;
        if (lastTick == curTick)
        {
            RemoveAt_14090D200(&self->list, i);
            entry->listIndex = -1;
        }
        ReleaseEntry_140B18DF0(entry, 0, isCurrent, 0, true);
        if (lastTick == curTick)
            entry->flags |= 0x20;
    }

    LeaveCriticalSection_1412969B0(g_Lock_16432BFC8);
    return removed;
}
