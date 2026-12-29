#include "tier1/utl_tree_unlink_offset.h"

namespace
{
template<class T>
static FORCEINLINE T Pin(T value)
{
    return (T)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)value));
}
using Tree = UtlTree::CUtlRBTree<u16, 160>;
using Node = UtlTree::RBNode<u16, 160>;

extern "C" Node* TreeLinks_14033FDE0(Tree*, u16);
extern "C" void Tree_RemoveRebalance_14033FE90(Tree*, u16);

}

// @decomp va=0x14033f820 symbol=UnlinkModelTreeNode_14033F820 status=cleaned name=UnlinkModelTreeNode subsys=network
extern "C" DECOMP_NOINLINE void UnlinkModelTreeNode_14033F820(Tree* self, u16 elem)
{
    const u16 invalid = static_cast<u16>(-1);
    if (elem == invalid)
        return;

    u16 removed;
    if (Pin(TreeLinks_14033FDE0(self, elem))->m_Left == invalid || TreeLinks_14033FDE0(self, elem)->m_Right == invalid)
        removed = elem;
    else
    {
        removed = TreeLinks_14033FDE0(self, elem)->m_Right;
        while (TreeLinks_14033FDE0(self, removed)->m_Left != invalid)
            removed = TreeLinks_14033FDE0(self, removed)->m_Left;
    }

    u16 first = TreeLinks_14033FDE0(self, removed)->m_Left;
    Node* links = TreeLinks_14033FDE0(self, removed);
    u16 child = first != invalid
        ? static_cast<volatile Node*>(links)->m_Left
        : static_cast<volatile Node*>(links)->m_Right;
    if (child != invalid)
    {
        u16 parent = Pin(TreeLinks_14033FDE0(self, removed)->m_Parent);
        self->m_pElements[child].m_Parent = parent;
    }
    if (removed != self->m_Root)
    {
        u16 left = TreeLinks_14033FDE0(self, TreeLinks_14033FDE0(self, removed)->m_Parent)->m_Left;
        u16 parent = TreeLinks_14033FDE0(self, removed)->m_Parent;
        Node* node = UtlTree::ParentAddress< Node >(self->m_pElements, parent);
        if (left == removed)
            node->m_Left = child;
        else
            node->m_Right = child;
    }
    else
        self->m_Root = child;

    u16 oldTag = TreeLinks_14033FDE0(self, removed)->m_Tag;
    if (removed != elem)
    {
        u16 oldParent = TreeLinks_14033FDE0(self, elem)->m_Parent;
        self->m_pElements[removed].m_Parent = oldParent;

        u16 oldRight = TreeLinks_14033FDE0(self, elem)->m_Right;
        self->m_pElements[removed].m_Right = oldRight;
        u16 oldLeft = TreeLinks_14033FDE0(self, elem)->m_Left;
        self->m_pElements[removed].m_Left = oldLeft;

        if (elem != self->m_Root)
        {
            u16 left = TreeLinks_14033FDE0(self, TreeLinks_14033FDE0(self, elem)->m_Parent)->m_Left;
            u16 parent = TreeLinks_14033FDE0(self, elem)->m_Parent;
            Node* node = UtlTree::ParentAddress< Node >(self->m_pElements, parent);
            if (left == elem)
                node->m_Left = removed;
            else
                node->m_Right = removed;
        }
        else
            self->m_Root = removed;

        if (TreeLinks_14033FDE0(self, removed)->m_Left != invalid)
            self->m_pElements[TreeLinks_14033FDE0(self, removed)->m_Left].m_Parent = removed;
        if (TreeLinks_14033FDE0(self, removed)->m_Right != invalid)
            self->m_pElements[TreeLinks_14033FDE0(self, removed)->m_Right].m_Parent = removed;
        u16 oldColor = TreeLinks_14033FDE0(self, elem)->m_Tag;
        self->m_pElements[removed].m_Tag = oldColor;
    }

    if (child != invalid && oldTag == 1)
        Tree_RemoveRebalance_14033FE90(self, child);
}
