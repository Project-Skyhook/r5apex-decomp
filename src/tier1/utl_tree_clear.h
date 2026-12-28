#pragma once
#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index)>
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
            tree->m_pElements[index].m_Right = tree->m_FirstFree;
            tree->m_pElements[index].m_Left = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        ++index;
        if (sizeof(Index) == 2)
        {
            Index next = invalid;
            if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated))
                next = index;
            index = next;
        }
        else
            index = static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated) ? index : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}
