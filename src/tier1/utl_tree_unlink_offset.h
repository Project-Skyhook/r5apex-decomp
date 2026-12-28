#pragma once
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace UtlTree
{
template<class NodeT>
static FORCEINLINE NodeT* ParentAddress(NodeT* nodes, u16 index)
{
    // Preserve the full address across the left/right branch.
    auto address = _mm_cvtsi64_si128(reinterpret_cast<u64>(nodes + index));
    return reinterpret_cast<NodeT*>(_mm_cvtsi128_si64(address));
}

template<class NodeT, class TreeT>
static FORCEINLINE NodeT* NodeAtOffset(TreeT* tree, size_t offset)
{
    auto* nodes = static_cast<volatile TreeT*>(tree)->m_pElements;
    return reinterpret_cast<NodeT*>(reinterpret_cast<u8*>(nodes) + offset);
}

// Detach a node and keep the successor's byte offset across link updates.
template<class TreeT, class NodeT, class IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*Rebalance)(TreeT*, IdxT)>
static FORCEINLINE void UnlinkByOffset(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    if (elem == invalid)
        return;

    IdxT removed;
    if (LinksFn(self, elem)->m_Left == invalid || LinksFn(self, elem)->m_Right == invalid)
        removed = elem;
    else
    {
        removed = LinksFn(self, elem)->m_Right;
        while (LinksFn(self, removed)->m_Left != invalid)
            removed = LinksFn(self, removed)->m_Left;
    }

    IdxT first = LinksFn(self, removed)->m_Left;
    NodeT* links = LinksFn(self, removed);
    IdxT child = first != invalid
        ? static_cast<volatile NodeT*>(links)->m_Left
        : static_cast<volatile NodeT*>(links)->m_Right;
    if (child != invalid)
    {
        IdxT parent = LinksFn(self, removed)->m_Parent;
        self->m_pElements[child].m_Parent = parent;
    }
    if (removed != self->m_Root)
    {
        IdxT left = LinksFn(self, LinksFn(self, removed)->m_Parent)->m_Left;
        IdxT parent = LinksFn(self, removed)->m_Parent;
        NodeT* node = ParentAddress(self->m_pElements, parent);
        if (left == removed)
            node->m_Left = child;
        else
            node->m_Right = child;
    }
    else
        self->m_Root = child;

    IdxT oldTag = LinksFn(self, removed)->m_Tag;
    if (removed != elem)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        size_t offset = sizeof(NodeT) * static_cast<size_t>(removed);
        if (sizeof(NodeT) == 16)
            offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset));
        NodeAtOffset<NodeT>(self, offset)->m_Parent = oldParent;

        IdxT oldRight = LinksFn(self, elem)->m_Right;
        NodeAtOffset<NodeT>(self, offset)->m_Right = oldRight;
        IdxT oldLeft = LinksFn(self, elem)->m_Left;
        NodeAtOffset<NodeT>(self, offset)->m_Left = oldLeft;

        if (elem != self->m_Root)
        {
            IdxT left = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left;
            IdxT parent = LinksFn(self, elem)->m_Parent;
            NodeT* node = ParentAddress(self->m_pElements, parent);
            if (left == elem)
                node->m_Left = removed;
            else
                node->m_Right = removed;
        }
        else
            self->m_Root = removed;

        if (LinksFn(self, removed)->m_Left != invalid)
            static_cast<volatile TreeT*>(self)->m_pElements[LinksFn(self, removed)->m_Left].m_Parent = removed;
        if (LinksFn(self, removed)->m_Right != invalid)
            static_cast<volatile TreeT*>(self)->m_pElements[LinksFn(self, removed)->m_Right].m_Parent = removed;
        IdxT oldColor = LinksFn(self, elem)->m_Tag;
        NodeAtOffset<NodeT>(self, offset)->m_Tag = oldColor;
    }

    if (child != invalid && oldTag == 1)
        Rebalance(self, child);
}
}
