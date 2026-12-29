#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: Visibility_FindQuery.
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

};

struct alignas(16) Visibility
{
    List<20> sets;
    List<24> queries;
    u16 unused;
    u16 active;
    u16 free;
    byte pad[10];
    __m128i counts;
};

extern "C" Visibility g_Visibility_1422B7DC0;

struct Query
{
    byte pad[12];
    int start, end;
    u16 flags, view;
};

FORCEINLINE Query& GetQuery(u16 i)
{
    return *reinterpret_cast<Query*>(&g_Visibility_1422B7DC0.queries.nodes[i]);
}

}

// @decomp va=0x140649b00 symbol=Visibility_FindQuery status=cleaned name=Visibility_FindQuery subsys=client_entities
extern "C" DECOMP_NOINLINE u16 Visibility_FindQuery(List<20>::Node* set, void*, int view)
{
    auto& queries = g_Visibility_1422B7DC0.queries;
    for (u16 index = queries.heads[set->group].first; index != 0xFFFF; index = queries.nodes[index].next)
    {
        Query& query = GetQuery(index);
        if ((query.view & 0xFEFF) == (view & ~0x100) && query.flags < 0x1000)
            return index;
    }
    return 0xFFFF;
}
