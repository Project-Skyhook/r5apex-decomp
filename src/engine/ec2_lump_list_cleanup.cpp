// Source Engine engine: RemoveAllMapLumps implementation.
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
extern "C" LumpList g_Lumps_141730E50;
}

// @decomp va=0x140223a70 symbol=RemoveAllMapLumps_140223A70 status=cleaned name=RemoveAllMapLumps subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveAllMapLumps_140223A70()
{
    if (g_Lumps_141730E50.last == 0xffff)
        return;
    u16 current = g_Lumps_141730E50.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_141730E50.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_141730E50.firstFree : next;
        } while (current != 0xffff);
        current = g_Lumps_141730E50.head;
    }
    const u16 firstFree = *reinterpret_cast<const volatile u16*>(&g_Lumps_141730E50.firstFree);
    g_Lumps_141730E50.endpoints = 0xffffffff;
    g_Lumps_141730E50.firstFree = current != 0xffff ? current : firstFree;
    g_Lumps_141730E50.allocated = 0;
}
