#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Visibility_FreeSet.
// ---------------------------------------------------------------------------

namespace
{
struct Head
{
    u16 first, last, count, previous, next;
};

template<int Size>
struct List
{
    struct Node
    {
        byte prefix[12];
        u16 group, generation;
        byte data[Size - 16];
        u16 prev, next;
    };

    Node* nodes;
    s64 capacity, growSize;
    Head* heads;
    byte reserved[0x28];
    u16* owners;
    u16 firstFree, count;
    int total;
    byte tail[8];

    FORCEINLINE void LinkAfter(u16 list, u16 prev, u16 index)
    {
        Node& node = nodes[index];
        node.prev = prev;
        if (prev == 0xFFFF)
        {
            node.next = heads[list].first;
            heads[list].first = index;
        }
        else
        {
            node.next = nodes[prev].next;
            nodes[prev].next = index;
        }
        if (node.next == 0xFFFF)
            heads[list].last = index;
        else
            nodes[node.next].prev = index;
        ++heads[list].count;
        if (owners)
            owners[index] = list;
    }

    FORCEINLINE void Unlink(u16 list, u16 index)
    {
        if (index >= total || nodes[index].prev == index)
            return;
        Node& node = nodes[index];
        if (node.prev != 0xffff)
            nodes[node.prev].next = node.next;
        else
            heads[list].first = node.next;
        if (node.next != 0xffff)
            nodes[node.next].prev = node.prev;
        else
            heads[list].last = node.prev;
        node.prev = node.next = index;
        --heads[list].count;
        if (owners)
            owners[index] = 0xffff;
    }
};

struct Visibility
{
    List<20> sets;
    List<24> queries;
    u16 unused;
    u16 active;
    u16 free;
};

extern "C" Visibility g_Visibility_1422B7DC0;
extern "C" void Unlink_14069B380(List<20>*, u16 list, u16 index);
}

// @decomp va=0x1406497c0 symbol=Visibility_FreeSet status=cleaned name=Visibility_FreeSet subsys=client_entities
extern "C" void Visibility_FreeSet(u16 index)
{
    auto& manager = g_Visibility_1422B7DC0;
    auto& sets = manager.sets;
    Unlink_14069B380(&sets, manager.active, index);
    u16 freeList = manager.free;
    Unlink_14069B380(&sets, freeList, index);
    sets.LinkAfter(freeList, 0xFFFF, index);
    ++sets.nodes[index].generation;
}
