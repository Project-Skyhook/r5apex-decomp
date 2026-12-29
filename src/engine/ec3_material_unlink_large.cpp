// Source Engine engine: UnlinkMaterial implementation.
#include "tier0/platform.h"

namespace
{
struct Node
{
    void* item;
    u16 prev, next;
};

struct List
{
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}

// @decomp va=0x1402aca30 symbol=UnlinkMaterial_1402ACA30 status=cleaned name=UnlinkMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    const u16 invalid = 0xffff;
    if (index >= list->capacity || index > list->last)
        return;

    if (list->nodes[index].prev == index)
        return;
    Node& node = list->nodes[index];

    if (node.prev != invalid)
        list->nodes[node.prev].next = node.next;
    else
        list->head = node.next;
    if (node.next != invalid)
        list->nodes[node.next].prev = node.prev;
    else
        list->tail = node.prev;

    node.prev = node.next = index;
    --list->count;
}
