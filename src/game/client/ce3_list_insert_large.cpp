#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InsertBefore.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    u16 data[3];
    u16 prev, next;
};
struct List
{
    Node* nodes;
    size_t capacity, grow;
    u16 head, tail, free, count, allocated, last;
};

constexpr u16 Invalid = 0xffff;
extern "C" u16 Allocate_1406BB000(List*);
extern "C" u16 Allocate_1406BB220(List*);

static FORCEINLINE bool Linked(List* list, u16 index)
{
    if (index >= u16(list->capacity) || index > list->last)
        return false;
    return list->nodes[index].prev != index;
}

static FORCEINLINE void Unlink(List* list, u16 index)
{
    if (!Linked(list, index))
        return;
    Node* node = &list->nodes[index];
    if (node->prev != Invalid)
        list->nodes[node->prev].next = node->next;
    else
        list->head = node->next;
    if (node->next != Invalid)
        list->nodes[node->next].prev = node->prev;
    else
        list->tail = node->prev;
    node->prev = node->next = index;
    --list->count;
}

static FORCEINLINE void LinkBefore(List* list, u16 before, u16 index)
{
    Unlink(list, index);
    Node* node = &list->nodes[index];
    node->next = before;
    u16 prev;
    if (before == Invalid)
    {
        node->prev = prev = list->tail;
        list->tail = index;
    }
    else
    {
        Node* target = &list->nodes[before];
        node->prev = prev = target->prev;
        target->prev = index;
    }
    if (prev == Invalid)
        list->head = index;
    else
        list->nodes[prev].next = index;
    ++list->count;
}
}

// @decomp va=0x1406b7920 symbol=InsertBefore_1406B7920 status=cleaned name=InsertBefore subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertBefore_1406B7920(List* list, u16 before)
{
    u16 index = Allocate_1406BB000(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}

// @decomp va=0x1406b7ae0 symbol=InsertBefore_1406B7AE0 status=cleaned name=InsertBefore subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertBefore_1406B7AE0(List* list, u16 before)
{
    u16 index = Allocate_1406BB220(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}
