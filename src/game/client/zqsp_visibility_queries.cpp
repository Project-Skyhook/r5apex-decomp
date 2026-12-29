#include "tier0/platform.h"

namespace
{
struct Head
{
    u16 first, last, count, previous, next;
};

template<int Size> struct Data;
template<> struct Data<20> { byte prefix[12]; u16 group, generation; int value; };
template<> struct Data<24> { byte prefix[12]; int pending; int value; u16 flags, spare; };

template<int Size>
struct List
{
    struct Node : Data<Size>
    {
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
};

struct Visibility
{
    List<20> sets;
    List<24> queries;
    u16 freeQueries;
    u16 active;
    u16 freeSets;
    byte gap[10];
    u16 counts[8];
};
extern "C" Visibility g_Visibility_1422B7DC0;
extern "C" void Unlink_14069B720(List<24>*, u16, u16);
extern "C" void Visibility_FreeSet(u16);
}

// @decomp va=0x1406498c0 symbol=VisibilityReleaseQueries_1406498C0 status=cleaned name=VisibilityReleaseQueries subsys=client_entities
extern "C" DECOMP_NOINLINE void VisibilityReleaseQueries_1406498C0(bool force)
{
    auto& manager = g_Visibility_1422B7DC0;
    auto& sets = manager.sets;
    auto& queries = manager.queries;
    for (u16 index = sets.heads[manager.active].first; index != 0xffff; )
    {
        auto& set = sets.nodes[index];
        u16 next = set.next;
        for (u16 query = queries.heads[set.group].first; query != 0xffff; )
        {
            auto& node = queries.nodes[query];
            u16 following = node.next;
            if (!force && (node.flags & 0x400))
                node.flags -= 0x400;
            else if (force || !node.pending)
            {
                --manager.counts[node.flags & 7];
                Unlink_14069B720(&queries, set.group, query);
                u16 freeList = manager.freeQueries;
                Unlink_14069B720(&queries, freeList, query);
                queries.LinkAfter(freeList, 0xffff, query);
            }
            query = following;
        }
        if (queries.heads[set.group].first == 0xffff)
            Visibility_FreeSet(index);
        index = next;
    }
}
