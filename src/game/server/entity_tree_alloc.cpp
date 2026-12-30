#include "tier1/utl_tree_storage.h"

namespace
{
struct Node
{
    u16 left, right, parent, tag;
    int key;
    void* data;
    s64 capacity;
    s64 growSize;
    int count;
};
static_assert(sizeof(Node) == 48, "Entity tree node size");
using TreeIterator = UtlTree::TreeIterator<u16>;
using TreeType = UtlTree::TreeStorage<u16, Node>;
extern "C" TreeType g_Tree_14238F190;
}

// @decomp va=0x140c8e500 size=546 symbol=AllocTreeNode_140C8E500 status=cleaned name=AllocateEntityTreeNode subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140C8E500()
{
    auto self = &g_Tree_14238F190;
    u16 elem;
    int first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        u16 last = self->m_LastAlloc.index;
        u16 limit = u16(self->m_nAllocationCount);
        auto next = [](u16 index, u16 limit) -> TreeIterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? TreeIterator(index) : TreeIterator(0xffff);
            }
            return u16(0) < limit ? TreeIterator(0) : TreeIterator(0xffff);
        };
        TreeIterator candidate = next(last, limit);
        if (candidate.index >= limit)
        {
            UtlTree::GrowTree(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pElements[elem].right;
    }
    const u64 idx = elem;
    const u64 slot = idx * (sizeof(Node) / sizeof(u64));
    u64* base = reinterpret_cast<u64*>(self->m_pElements);
    reinterpret_cast<Node*>(base + slot)->data = nullptr;
    reinterpret_cast<Node*>(base + slot)->capacity = 0;
    reinterpret_cast<Node*>(base + slot)->growSize = 0;
    reinterpret_cast<Node*>(base + slot)->count = 0;
    reinterpret_cast<Node*>(base + slot)->key = 0;
    self->m_pCachedElements = self->m_pElements;
    return elem;
}
