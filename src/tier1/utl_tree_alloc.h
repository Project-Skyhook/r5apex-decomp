#pragma once
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace UtlTree
{
// Detach a node without returning its storage to the free list.
template<class TreeT, class NodeT, class IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*Rebalance)(TreeT*, IdxT)>
static FORCEINLINE void UnlinkNode(TreeT* self, IdxT elem)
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
        if (left == removed)
            static_cast<volatile TreeT*>(self)->m_pElements[parent].m_Left = child;
        else
            static_cast<volatile TreeT*>(self)->m_pElements[parent].m_Right = child;
    }
    else
        self->m_Root = child;

    IdxT oldTag = LinksFn(self, removed)->m_Tag;
    if (removed != elem)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        u64 address;
        _addcarry_u64(0, sizeof(NodeT) * removed,
            reinterpret_cast<u64>(static_cast<volatile TreeT*>(self)->m_pElements), &address);
        reinterpret_cast<NodeT*>(address)->m_Parent = oldParent;

        IdxT oldRight = LinksFn(self, elem)->m_Right;
        NodeT* rightNode = static_cast<volatile TreeT*>(self)->m_pElements;
        rightNode[removed].m_Right = oldRight;
        IdxT oldLeft = LinksFn(self, elem)->m_Left;
        self->m_pElements[removed].m_Left = oldLeft;

        if (elem != self->m_Root)
        {
            IdxT left = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left;
            IdxT parent = LinksFn(self, elem)->m_Parent;
            if (left == elem)
                self->m_pElements[parent].m_Left = removed;
            else
                self->m_pElements[parent].m_Right = removed;
        }
        else
            self->m_Root = removed;

        if (LinksFn(self, removed)->m_Left != invalid)
            static_cast<volatile TreeT*>(self)->m_pElements[LinksFn(self, removed)->m_Left].m_Parent = removed;
        if (LinksFn(self, removed)->m_Right != invalid)
            static_cast<volatile TreeT*>(self)->m_pElements[LinksFn(self, removed)->m_Right].m_Parent = removed;
        IdxT oldColor = LinksFn(self, elem)->m_Tag;
        NodeT* colorNode = static_cast<volatile TreeT*>(self)->m_pElements;
        colorNode[removed].m_Tag = oldColor;
    }

    if (child != invalid && oldTag == 1)
        Rebalance(self, child);
}

}
