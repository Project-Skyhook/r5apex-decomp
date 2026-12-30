#include "tier0/pointer_bits.h"
// Linked list unlink helper for 40-byte nodes.
#include "tier1/utlindexedlist.h"

namespace LinkedUnlink40
{
struct Node
{
    u8 object[0x20];
    u16 prev, next;
    u32 pad;
};
static_assert(sizeof(Node) == 0x28, "Node");

using List = CUtlIndexedList<Node>;
}
extern "C" LinkedUnlink40::List g_List_14172DD30;

// @decomp va=0x1401e0370 symbol=LinkedList40_Unlink_1401E0370 status=cleaned name=sub_1401e0370 subsys=engine_core
extern "C" DECOMP_NOINLINE void LinkedList40_Unlink_1401E0370(void*, u16 index)
{
    auto& list = g_List_14172DD30;
    if (index < list.m_nAlloc && index <= list.m_LastAlloc && PointerOps::ThroughCarry(list.m_pMemory)[index].prev != index)
    {
        LinkedUnlink40::Node& node = list.m_pMemory[index];
        if (node.prev != 0xffff)
            list.m_pMemory[node.prev].next = node.next;
        else
            list.m_Head = node.next;
        if (node.next != 0xffff)
            list.m_pMemory[node.next].prev = node.prev;
        else
            list.m_Tail = node.prev;
        node.prev = node.next = index;
        --list.m_NumElems;
    }
}
