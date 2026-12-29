// Engine core: clears and releases entries from a secondary lump list.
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
extern "C" LumpList g_Lumps_141732E70;
}

// @decomp va=0x140223b00 symbol=ClearLumpList_140223B00 status=cleaned name=ClearLumpList subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpList_140223B00()
{
    if (g_Lumps_141732E70.last == 0xffff)
        return;
    u16 current = g_Lumps_141732E70.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_141732E70.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_141732E70.firstFree : next;
        } while (current != 0xffff);
        current = g_Lumps_141732E70.head;
    }
    const u16 firstFree = *reinterpret_cast<const volatile u16*>(&g_Lumps_141732E70.firstFree);
    g_Lumps_141732E70.endpoints = 0xffffffff;
    g_Lumps_141732E70.firstFree = current != 0xffff ? current : firstFree;
    g_Lumps_141732E70.allocated = 0;
}
