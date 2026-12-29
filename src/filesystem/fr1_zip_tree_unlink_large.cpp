// Source Engine filesystem: ZipTree_Unlink implementation.
#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 64>;
using Node = UtlTree::RBNode<int, 64>;
extern "C" Node* Links_140392C90(Tree*, int);
extern "C" void Rebalance_140393400(Tree*, int);

static FORCEINLINE void Replace(Tree* tree, int node, int replacement)
{
    if (node != tree->m_Root)
    {
        if (Links_140392C90(tree, Links_140392C90(tree, node)->m_Parent)->m_Left == node)
            tree->m_pElements[Links_140392C90(tree, node)->m_Parent].m_Left = replacement;
        else
            tree->m_pElements[Links_140392C90(tree, node)->m_Parent].m_Right = replacement;
    }
    else
        tree->m_Root = replacement;
}
}

// @decomp va=0x140392d20 symbol=ZipTree_Unlink_140392D20 status=cleaned name=ZipTree_Unlink subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ZipTree_Unlink_140392D20(Tree* tree, int node)
{
    if (node == -1)
        return;
    int next;
    if (Links_140392C90(tree, node)->m_Left == -1 || Links_140392C90(tree, node)->m_Right == -1)
        next = node;
    else
    {
        next = Links_140392C90(tree, node)->m_Right;
        while (Links_140392C90(tree, next)->m_Left != -1)
            next = Links_140392C90(tree, next)->m_Left;
    }

    int child = Links_140392C90(tree, next)->m_Left != -1 ?
        Links_140392C90(tree, next)->m_Left : Links_140392C90(tree, next)->m_Right;
    if (child != -1)
    {
        int parent = Links_140392C90(tree, next)->m_Parent;
        tree->m_pElements[child].m_Parent = parent;
    }
    Replace(tree, next, child);

    int color = Links_140392C90(tree, next)->m_Tag;
    if (next != node)
    {
        int parent = Links_140392C90(tree, node)->m_Parent;
        tree->m_pElements[next].m_Parent = parent;
        int right = Links_140392C90(tree, node)->m_Right;
        tree->m_pElements[next].m_Right = right;
        int left = Links_140392C90(tree, node)->m_Left;
        tree->m_pElements[next].m_Left = left;
        Replace(tree, node, next);
        if (Links_140392C90(tree, next)->m_Left != -1)
            tree->m_pElements[Links_140392C90(tree, next)->m_Left].m_Parent = next;
        if (Links_140392C90(tree, next)->m_Right != -1)
            tree->m_pElements[Links_140392C90(tree, next)->m_Right].m_Parent = next;
        int tag = Links_140392C90(tree, node)->m_Tag;
        tree->m_pElements[next].m_Tag = tag;
    }
    if (child != -1 && color == 1)
        Rebalance_140393400(tree, child);
}
