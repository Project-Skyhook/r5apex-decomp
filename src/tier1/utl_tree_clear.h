#pragma once
#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index),
    typename NextIndex = Index>
static FORCEINLINE void RemoveAll(CUtlRBTree<Index, Size>* tree)
{
    constexpr Index invalid = static_cast<Index>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    Index index = 0;
    index = static_cast<Count>(index) >= static_cast<Count>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            // The left and right links occupy the first two index slots of each node.
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            reinterpret_cast<Index*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<Index*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        Index candidate = index + 1;
        if (sizeof(Index) == 2)
        {
            NextIndex next = static_cast<NextIndex>(invalid);
            if (static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated))
                next = candidate;
            index = next;
        }
        else
            index = static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated) ? candidate : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}

template <size_t NodeSize, size_t ValueOffset, class LinksFn, class ReleaseFn>
static DECOMP_FORCEINLINE void ClearTreeValues(CUtlRBTree<u16, NodeSize>* tree,
    LinksFn getLinks, ReleaseFn releaseValue)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = static_cast<u16>(index) >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<u16>(index) < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && getLinks(tree, index)->m_Left != index)
        {
            auto* node = &tree->m_pElements[index];
            releaseValue(node->m_pad + ValueOffset);
            tree->m_pElements[index].m_Right = tree->m_FirstFree;
            tree->m_pElements[index].m_Left = index;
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

template <size_t NodeSize, class LinksFn, class ReleaseFn, class PurgeFn>
static DECOMP_FORCEINLINE void PurgeTreeValues(CUtlRBTree<u16, NodeSize>* tree,
    LinksFn getLinks, ReleaseFn releaseValue, PurgeFn purge)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    ClearTreeValues<NodeSize, 0>(tree, getLinks, releaseValue);
    tree->m_FirstFree = invalid;
    purge(&tree->m_pElements);
    tree->m_LastAlloc = invalid;
}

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
