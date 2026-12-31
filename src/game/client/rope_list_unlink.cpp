#include "tier0/pointer_bits.h"

namespace
{
struct Rope;
struct Entry
{
    Rope* rope;
    int previous;
    int next;
};

struct RopeList
{
    Entry* entries;
    u32 capacity;
    byte pad[12];
    int first;
    int tail;
    int firstFree;
    int count;
    int allocated;
    int last;
};
extern "C" RopeList g_List_1422D7D10;
}

// @decomp va=0x1407118c0 size=133 status=cleaned symbol=UnlinkRope_1407118C0 subsys=client_entities
extern "C" DECOMP_NOINLINE void UnlinkRope_1407118C0(void*, s32 elem)
{
    if (static_cast<u32>(elem) >= g_List_1422D7D10.capacity || elem > g_List_1422D7D10.last)
        return;
    Entry* mem = g_List_1422D7D10.entries;
    if (mem[elem].previous == elem)
        return;
    s32 next = mem[elem].next;
    _ReadWriteBarrier();
    Entry* n = &PointerOps::ThroughSimd(mem)[elem];
    if (n->previous != -1)
    {
        mem[n->previous].next = next;
        mem = g_List_1422D7D10.entries;
    }
    else
    {
        g_List_1422D7D10.first = next;
    }
    if (n->next != -1)
        mem[n->next].previous = n->previous;
    else
        g_List_1422D7D10.tail = n->previous;
    n->next = elem;
    n->previous = elem;
    --g_List_1422D7D10.count;
}
