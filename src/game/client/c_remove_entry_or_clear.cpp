// Source Engine client_entities: Removes one specified entry or clears all entries from a tracked entity list.

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    byte pad0[0x7a0];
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

    FORCEINLINE int Find(Entry* target) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (items[i].entry == target)
                return i;
        }
        return -1;
    }
};

struct Manager
{
    byte pad0[0x10];
    ItemList list;      // 0x10
};

extern "C" void RemoveAt_14090D200(ItemList* list, int index);
extern "C" void ReleaseEntry_140B18DF0(Entry* entry, int a2, bool flag1, int a4, bool flag2);
}

// @decomp va=0x1409048d0 symbol=RemoveEntryOrClear_1409048D0 status=cleaned name=sub_1409048d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveEntryOrClear_1409048D0(Manager* self, Entry* target)
{
    int count = self->list.count;
    if (target)
    {
        int idx = -1;
        for (int i = 0; i < count; ++i)
        {
            if (self->list.items[i].entry == target)
            {
                idx = i;
                break;
            }
        }
        if (idx != -1)
        {
            RemoveAt_14090D200(&self->list, idx);
            target->listIndex = -1;
            ReleaseEntry_140B18DF0(target, 0, true, 0, false);
            target->flags |= 0x20;
        }
        return;
    }

    for (int i = count - 1; i >= 0; --i)
    {
        u64 off;
        _addcarry_u64(0, static_cast<u64>(static_cast<s64>(i) * 0x28), 0, &off);
        Entry* entry = *reinterpret_cast<Entry**>(reinterpret_cast<byte*>(self->list.items) + off + 0x20);
        RemoveAt_14090D200(&self->list, i);
        entry->listIndex = -1;
        ReleaseEntry_140B18DF0(entry, 0, true, 0, false);
        entry->flags |= 0x20;
    }
}
