// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_ops.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u32, 24>;
using Node = RBNode<u32, 24>;

extern "C" Node* TreeLinks_14048AC60(TreeType*, u32);

// @decomp va=0x14048b3a0 symbol=RotateLeft_14048B3A0 status=cleaned name=sub_14048b3a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateLeft_14048B3A0(TreeType* tree, u32 elem)
{
    u32 right = TreeLinks_14048AC60(tree, elem)->m_Right;
    u32 child = TreeLinks_14048AC60(tree, right)->m_Left;
    static_cast<volatile TreeType*>(tree)->m_pElements[elem].m_Right = child;
    if (TreeLinks_14048AC60(tree, right)->m_Left != static_cast<u32>(-1))
        tree->m_pElements[TreeLinks_14048AC60(tree, right)->m_Left].m_Parent = elem;

    s64 promoted;
    if (right != static_cast<u32>(-1))
    {
        u32 oldParent = TreeLinks_14048AC60(tree, elem)->m_Parent;
        tree->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = static_cast<u32>(-1);

    if (elem != tree->m_Root)
    {
        u32 left = TreeLinks_14048AC60(tree, TreeLinks_14048AC60(tree, elem)->m_Parent)->m_Left;
        u32 parent = TreeLinks_14048AC60(tree, elem)->m_Parent;
        Node* nodes = tree->m_pElements;
        if (left == elem)
            nodes[parent].m_Left = right;
        else
            nodes[parent].m_Right = right;
    }
    else
        tree->m_Root = right;
    tree->m_pElements[promoted].m_Left = elem;
    if (elem != static_cast<u32>(-1))
        tree->m_pElements[elem].m_Parent = right;
}

// @decomp va=0x14048b4c0 symbol=RotateRight_14048B4C0 status=cleaned name=sub_14048b4c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RotateRight_14048B4C0(TreeType* tree, u32 elem)
{
    u32 left = TreeLinks_14048AC60(tree, elem)->m_Left;
    u32 child = TreeLinks_14048AC60(tree, left)->m_Right;
    tree->m_pElements[elem].m_Left = child;
    if (TreeLinks_14048AC60(tree, left)->m_Right != static_cast<u32>(-1))
    {
        u32 childIndex = TreeLinks_14048AC60(tree, left)->m_Right;
        tree->m_pElements[childIndex].m_Parent = elem;
    }

    s64 promoted;
    if (left != static_cast<u32>(-1))
    {
        u32 oldParent = TreeLinks_14048AC60(tree, elem)->m_Parent;
        tree->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = static_cast<u32>(-1);

    if (elem != tree->m_Root)
    {
        u32 right = TreeLinks_14048AC60(tree, TreeLinks_14048AC60(tree, elem)->m_Parent)->m_Right;
        u32 parent = TreeLinks_14048AC60(tree, elem)->m_Parent;
        Node* nodes = tree->m_pElements;
        if (right == elem)
            nodes[parent].m_Right = left;
        else
            nodes[parent].m_Left = left;
    }
    else
        tree->m_Root = left;
    tree->m_pElements[promoted].m_Right = elem;
    if (elem != static_cast<u32>(-1))
    {
        reinterpret_cast<Node*>(elem * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType*>(tree)->m_pElements))->m_Parent = left;
    }
}
