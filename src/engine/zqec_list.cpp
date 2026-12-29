// Engine core: clears and releases entries from a lump list.
#include "tier0/platform.h"

namespace
{
struct LumpNode
{
    void* lump;
    u16 preceding, following;
    unsigned flags;
};
struct LumpList
{
    LumpNode* elements;
    byte reserved[16];
    union
    {
        unsigned endpoints;
        struct
        {
            u16 head, tail;
        };
    };
    u16 firstFree, allocated, count, last;
};
extern "C" LumpList g_Lumps_1417314F0;
}

// @decomp va=0x1402236b0 symbol=ClearLumpList_1402236B0 status=cleaned name=ClearLumpList subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpList_1402236B0()
{
    if (g_Lumps_1417314F0.last == 0xffff)
        return;
    u16 current = g_Lumps_1417314F0.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_1417314F0.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_1417314F0.firstFree : next;
        } while (current != 0xffff);
        g_Lumps_1417314F0.firstFree = g_Lumps_1417314F0.head != 0xffff ? g_Lumps_1417314F0.head : g_Lumps_1417314F0.firstFree;
    }
    g_Lumps_1417314F0.endpoints = 0xffffffff;
    g_Lumps_1417314F0.allocated = 0;
}
