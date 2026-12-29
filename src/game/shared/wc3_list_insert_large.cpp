// Source Engine game/shared: AddWeaponToList implementation.
#include "tier0/platform.h"

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct List
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

extern "C" List g_List_1427D48D8;
extern "C" List g_List_1427D4908;
extern "C" u16 Allocate_141029210(List*);
extern "C" void Unlink_1402ACA30(List*, u16);

static FORCEINLINE void AddToHead(List& list, byte* value)
{
    u16 index = Allocate_141029210(&list);
    if (index == 0xffff)
        return;
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (linked)
        Unlink_1402ACA30(&list, index);

    Node& node = list.nodes[index];
    node.prev = 0xffff;
    node.next = list.head;
    list.head = index;
    if (node.next == 0xffff)
        list.tail = index;
    else
        list.nodes[node.next].prev = index;
    ++list.count;
    list.nodes[index].object = value;
}
}

// @decomp va=0x140feb250 symbol=AddWeaponToList_140FEB250 status=cleaned name=AddWeaponToList subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AddWeaponToList_140FEB250(void*, byte* value, bool primary)
{
    if (primary)
        AddToHead(g_List_1427D48D8, value);
    else
        AddToHead(g_List_1427D4908, value);
}
