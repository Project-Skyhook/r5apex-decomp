#include "tier0/platform.h"

namespace
{
struct ListNode
{
    u8 value[20];
    u16 previous, next;
};
struct ListHead
{
    u16 first, last, count;
    u16 previous, next;
};
struct MultiList
{
    ListNode* nodes;
    u8 storage[16];
    ListHead* lists;
    u8 listStorage[16];
    u16 firstList;
    u8 reserved[30];
    u16 freeHead, count;
    int allocated;
};
}

// @decomp va=0x1406b3790 symbol=ClientMultiList_RemoveAll status=cleaned name=ClientMultiList_RemoveAll subsys=client_entities
extern "C" void ClientMultiList_RemoveAll(MultiList* self)
{
    if (!self->allocated)
        return;

    // Link the free nodes in ascending order. A free node points back to itself.
    u16 freeHead = 0xffff;
    for (int i = self->allocated - 1; i >= 0; --i)
    {
        const u32 index = static_cast<u16>(i);
        self->nodes[index].next = freeHead;
        self->nodes[index].previous = static_cast<u16>(index);
        freeHead = static_cast<u16>(index);
    }

    self->freeHead = 0;
    for (u16 i = self->firstList; i != 0xffff; i = self->lists[i].next)
    {
        self->lists[i].first = 0xffff;
        self->lists[i].last = 0xffff;
        self->lists[i].count = 0;
    }
    self->count = 0;
}
