// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_alloc_rebalance.h"

namespace ServerTreeBalance
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
extern "C" Tree g_Tree_1427BCB20;
extern "C" Node* Links_140E7DD00(Tree*, u16);
}
using namespace ServerTreeBalance;

// @decomp va=0x140e7ef40 size=365 symbol=RotateLeft_140E7EF40 status=cleaned name=CUtlRBTree_RotateLeft subsys=server_and_world
extern "C" DECOMP_NOINLINE void RotateLeft_140E7EF40(Tree*, u16 elem)
{
    auto tree = &g_Tree_1427BCB20;
    u16 right = Links_140E7DD00(tree, elem)->m_Right;
    u16 child = Links_140E7DD00(tree, right)->m_Left;
    tree->m_pElements[elem].m_Right = child;
    if (Links_140E7DD00(tree, right)->m_Left != 0xffff)
        tree->m_pElements[Links_140E7DD00(tree, right)->m_Left].m_Parent = elem;

    s64 promoted;
    if (right != 0xffff)
    {
        u16 oldParent = Links_140E7DD00(tree, elem)->m_Parent;
        tree->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xffff;

    if (elem != tree->m_Root)
    {
        u16 left = Links_140E7DD00(tree, Links_140E7DD00(tree, elem)->m_Parent)->m_Left;
        u16 parent = Links_140E7DD00(tree, elem)->m_Parent;
        if (left == elem)
            tree->m_pElements[parent].m_Left = right;
        else
            tree->m_pElements[parent].m_Right = right;
    }
    else
        tree->m_Root = right;
    tree->m_pElements[promoted].m_Left = elem;
    if (elem != 0xffff)
        tree->m_pElements[elem].m_Parent = right;
}

// @decomp va=0x140e7f0b0 size=367 symbol=RotateRight_140E7F0B0 status=cleaned name=CUtlRBTree_RotateRight subsys=server_and_world
extern "C" DECOMP_NOINLINE void RotateRight_140E7F0B0(Tree*, u16 elem)
{
    auto tree = &g_Tree_1427BCB20;
    u16 left = Links_140E7DD00(tree, elem)->m_Left;
    u16 child = Links_140E7DD00(tree, left)->m_Right;
    tree->m_pElements[elem].m_Left = child;
    if (Links_140E7DD00(tree, left)->m_Right != 0xffff)
    {
        u16 childIndex = Links_140E7DD00(tree, left)->m_Right;
        tree->m_pElements[childIndex].m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xffff)
    {
        u16 oldParent = Links_140E7DD00(tree, elem)->m_Parent;
        tree->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xffff;

    if (elem != tree->m_Root)
    {
        u16 right = Links_140E7DD00(tree, Links_140E7DD00(tree, elem)->m_Parent)->m_Right;
        u16 parent = Links_140E7DD00(tree, elem)->m_Parent;
        if (right == elem)
            tree->m_pElements[parent].m_Right = left;
        else
            tree->m_pElements[parent].m_Left = left;
    }
    else
        tree->m_Root = left;
    tree->m_pElements[promoted].m_Right = elem;
    if (elem != 0xffff)
        tree->m_pElements[elem].m_Parent = left;
}
