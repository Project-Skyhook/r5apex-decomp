// Source Engine filesystem: FileList_Unlink implementation.
#include "tier0/platform.h"

namespace {
struct Node {
    void* object;
    u16 prev, next;
};
struct FileList {
    Node* nodes;
    u16 capacity;
    u8 reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}
extern "C" FileList g_FileList_141877440;

// @decomp va=0x140393790 symbol=FileList_Unlink_393790 status=cleaned name=FileList_Unlink subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileList_Unlink_393790(void*, u16 index)
{
    auto& list = g_FileList_141877440;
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
