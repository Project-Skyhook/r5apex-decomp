#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClientList_Unlink.
// ---------------------------------------------------------------------------

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct ClientList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}
extern "C" ClientList g_ClientList_142315370;

// @decomp va=0x14084b7a0 symbol=ClientList_Unlink_84b7a0 status=cleaned name=ClientList_Unlink subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientList_Unlink_84b7a0(void*, u16 index)
{
    auto& list = g_ClientList_142315370;
    if (index >= list.capacity || index > list.last)
        return;
    if (list.nodes[index].prev == index)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
