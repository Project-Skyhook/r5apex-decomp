#pragma once
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace ServerTree
{
struct InvalidLinks
{
    u16 left, right, parent, tag;

    InvalidLinks()
    {
        _ReadWriteBarrier();
        left = 0xffff;
        right = 0xffff;
        parent = 0xffff;
        tag = 1;
    }
};

// Return each occupied node to the free list without releasing the tree storage.
template<size_t NodeSize, UtlTree::CUtlRBTree<u16, NodeSize>& GlobalTree, class Links, class Destroy>
static FORCEINLINE void Clear(Links links, Destroy destroy)
{
    auto* tree = &GlobalTree;
    constexpr u16 invalid = 0xffffu;
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    const u16 allocCount = static_cast<u16>(tree->m_nNumAllocated);
    index = index >= allocCount ? invalid : index;
    while (index != invalid)
    {
        if (index < static_cast<u16>(tree->m_nNumAllocated) && index <= tree->m_LastAlloc && links(tree, index)->m_Left != index)
        {
            destroy(tree, index);
            const size_t offset = index * (NodeSize / sizeof(u16));
            reinterpret_cast<u16*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<u16*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}
