#pragma once

#include "tier1/material_list.h"

namespace
{
using MaterialList::List;

static DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    MaterialList::Unlink(list, index);
}

static FORCEINLINE u16 LinkMovieSlot(List* list, u16 slot)
{
    u16 index = 0xffff;
    if (slot != 0xffff)
    {
        UnlinkMaterial_1402ACA30(list, slot);
        auto& node = list->nodes[slot];
        node.next = 0xffff;
        u16 tail = list->tail;
        node.prev = tail;
        list->tail = slot;
        if (tail == 0xffff)
            list->head = slot;
        else
            list->nodes[tail].next = slot;
        ++list->count;
        index = slot;
    }
    return index;
}
}
