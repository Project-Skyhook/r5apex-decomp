#include "tier0/pointer_bits.h"
// Linked list unlink helper for 32-byte nodes.
#include "tier1/utlindexedlist.h"

namespace LinkedUnlink32
{
struct Node
{
    u8 object[0x18];
    u16 prev, next;
    u32 pad;
};
static_assert(sizeof(Node) == 0x20, "Node");

using List = CUtlIndexedList<Node>;
}
extern "C" LinkedUnlink32::List g_List_141F2F590;

// @decomp va=0x1406b69a0 symbol=LinkedList32_Unlink_1406B69A0 status=cleaned name=sub_1406b69a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void LinkedList32_Unlink_1406B69A0(void*, u16 index)
{
    auto& list = g_List_141F2F590;
    if (index < list.m_nAlloc && index <= list.m_LastAlloc && list.m_pMemory[index].prev != index)
    {
        LinkedUnlink32::Node& node = PointerOps::ThroughSimd(list.m_pMemory)[index];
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
