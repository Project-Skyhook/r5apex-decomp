// VGui: unlinks a node from a 32-bit indexed VGui red-black tree.
#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;
extern "C" Node* RBTree_Links32_1404b6910(Tree*, int);
extern "C" void Tree_RemoveRebalance_1404B69A0(Tree*, int);

static FORCEINLINE void Replace(Tree* tree, int node, int replacement)
{
    if (node != tree->m_Root)
    {
        if (RBTree_Links32_1404b6910(tree, RBTree_Links32_1404b6910(tree, node)->m_Parent)->m_Left == node)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, node)->m_Parent].m_Left = replacement;
        else
            tree->m_pElements[RBTree_Links32_1404b6910(tree, node)->m_Parent].m_Right = replacement;
    }
    else
        tree->m_Root = replacement;
}
}

// @decomp va=0x1404b66b0 symbol=VGuiTree_Unlink_1404B66B0 status=cleaned name=VGuiTree_Unlink subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiTree_Unlink_1404B66B0(Tree* tree, int node)
{
    if (node == -1)
        return;
    int next;
    if (RBTree_Links32_1404b6910(tree, node)->m_Left == -1 || RBTree_Links32_1404b6910(tree, node)->m_Right == -1)
        next = node;
    else
    {
        next = RBTree_Links32_1404b6910(tree, node)->m_Right;
        while (RBTree_Links32_1404b6910(tree, next)->m_Left != -1)
            next = RBTree_Links32_1404b6910(tree, next)->m_Left;
    }

    int child = RBTree_Links32_1404b6910(tree, next)->m_Left != -1 ?
        RBTree_Links32_1404b6910(tree, next)->m_Left : RBTree_Links32_1404b6910(tree, next)->m_Right;
    if (child != -1)
    {
        int parent = RBTree_Links32_1404b6910(tree, next)->m_Parent;
        tree->m_pElements[child].m_Parent = parent;
    }
    Replace(tree, next, child);

    int color = RBTree_Links32_1404b6910(tree, next)->m_Tag;
    if (next != node)
    {
        int parent = RBTree_Links32_1404b6910(tree, node)->m_Parent;
        tree->m_pElements[next].m_Parent = parent;
        int right = RBTree_Links32_1404b6910(tree, node)->m_Right;
        tree->m_pElements[next].m_Right = right;
        int left = RBTree_Links32_1404b6910(tree, node)->m_Left;
        tree->m_pElements[next].m_Left = left;
        Replace(tree, node, next);
        if (RBTree_Links32_1404b6910(tree, next)->m_Left != -1)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, next)->m_Left].m_Parent = next;
        if (RBTree_Links32_1404b6910(tree, next)->m_Right != -1)
            tree->m_pElements[RBTree_Links32_1404b6910(tree, next)->m_Right].m_Parent = next;
        int tag = RBTree_Links32_1404b6910(tree, node)->m_Tag;
        tree->m_pElements[next].m_Tag = tag;
    }
    if (child != -1 && color == 1)
        Tree_RemoveRebalance_1404B69A0(tree, child);
}
