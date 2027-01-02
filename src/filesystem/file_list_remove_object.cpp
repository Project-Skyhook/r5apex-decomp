#include "tier0/index_bits.h"
#include "filesystem/file_list.h"

namespace FileSystemList
{
struct RefObject
{
    struct Methods
    {
        void* reserved[0x98 / sizeof(void*)];
        void (*release)(RefObject*, unsigned);
    }* methods;
};
static DECOMP_NOINLINE void FileList_Unlink_140393790(Node*, u16 index)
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

// @decomp va=0x140391df0 symbol=FileList_RemoveObject_140391DF0 status=cleaned name=FileList_RemoveObject subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileList_RemoveObject_140391DF0(RefObject* object)
{
    auto& list = g_FileList_141877440;
    const u16 end = 0xffff;
    u16 index = list.head;
    if (index != end)
    {
        Node* nodes = list.nodes;
        do
        {
            const u32 slot = index;
            if (nodes[slot].object == object)
            {
                const u16 sentinel = IndexOps::ThroughSimd(end);
                if (index != sentinel)
                {
                    FileList_Unlink_140393790(nodes, index);
                    Node* storage = list.nodes;
                    _WriteBarrier();
                    u16 freeIndex = IndexOps::ThroughCarry(list.freeHead);
                    storage[slot].next = freeIndex;
                    list.freeHead = index;
                }
                break;
            }
            index = nodes[slot].next;
        } while (index != end);
    }
    if (object)
        return object->methods->release(object, 1u);
}

}
