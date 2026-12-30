// @decomp-ltcg
#include "tier0/platform.h"

#include "tier1/material_list.h"

using namespace MaterialList;

static DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    Unlink(list, index);
}

// @decomp va=0x140698440 symbol=RemoveClientMaterial_140698440 status=cleaned name=RemoveClientMaterial subsys=client_entities
extern "C" DECOMP_NOINLINE bool RemoveClientMaterial_140698440(List* list, void* const* value)
{
    u16 index = list->head;
    while (index != 0xffff && list->nodes[index].item != *value)
        index = list->nodes[index].next;
    if (index == 0xffff)
        return false;
    UnlinkMaterial_1402ACA30(list, index);
    list->nodes[index].next = list->freeHead;
    list->freeHead = index;
    return true;
}
