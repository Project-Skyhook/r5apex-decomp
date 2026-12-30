#include "tier0/platform.h"

#include <string.h>

namespace
{
struct SoundSlot
{
    u16 next, prev;
    u8 reserved[0x3f];
    u8 list;
    u8 padding[4];
};
static_assert(sizeof(SoundSlot) == 72, "Sound slot stride");
struct SoundLists
{
    u8 reserved[0xadc];
    SoundSlot slots[2305];
    u16 head[10];
    int count[10];
};
extern "C" SoundLists g_Lists_1655B9600;

// Slot zero is the null link. Moving or allocating a slot requires a live index.
static FORCEINLINE SoundSlot* GetSlot(u16 index)
{
    if (!index)
        return nullptr;
    return &g_Lists_1655B9600.slots[index];
}
}

// @decomp va=0x140952140 symbol=MoveSoundSlot_140952140 status=cleaned name=MoveSoundSlot subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void MoveSoundSlot_140952140(u16 index, int list)
{
    SoundLists& lists = g_Lists_1655B9600;
    SoundSlot* slot = GetSlot(index);
    if (slot->prev)
        lists.slots[slot->prev].next = slot->next;
    else
        lists.head[slot->list] = slot->next;
    if (slot->next)
        lists.slots[slot->next].prev = slot->prev;
    --lists.count[slot->list];
    slot->list = u8(list);
    ++lists.count[list];
    slot->next = lists.head[list];
    slot->prev = 0;
    if (lists.head[list])
        lists.slots[lists.head[list]].prev = index;
    lists.head[list] = index;
}

// @decomp va=0x140952220 symbol=AllocateSoundSlot_140952220 status=cleaned name=AllocateSoundSlot subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 AllocateSoundSlot_140952220(int list)
{
    u16 index = g_Lists_1655B9600.head[0];
    MoveSoundSlot_140952140(index, list);
    SoundSlot* slot = GetSlot(index);
    memset(&slot->prev, 0, sizeof(*slot) - sizeof(u16));
    slot->list = u8(list);
    return index;
}
