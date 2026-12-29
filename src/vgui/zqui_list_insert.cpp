// VGui: inserts an entry before a target node in a list.
#include "tier0/platform.h"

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
extern "C" u16 LinkedList10_AllocNode_1404820F0(List*);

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

// @decomp va=0x140481bf0 symbol=InsertBefore_140481BF0 status=cleaned name=InsertBefore subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 InsertBefore_140481BF0(List* list, u16 before)
{
    u16 index = LinkedList10_AllocNode_1404820F0(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}
