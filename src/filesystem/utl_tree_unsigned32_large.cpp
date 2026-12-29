// Source Engine filesystem: red-black tree left/right rotations for uint32-indexed maps.
#include "tier1/utl_tree_ops.h"

namespace
{
using Index = u32;
using Node = UtlTree::RBNode<Index, 32>;
using Tree = UtlTree::CUtlRBTree<Index, 32>;
constexpr Index Invalid = ~Index(0);
extern "C" Node* TreeLinks_1403A6D90(Tree*, Index);
}

// @decomp va=0x1403a7420 symbol=RotateLeft_1403A7420 status=cleaned name=RotateLeft subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateLeft_1403A7420(Tree* tree, Index elem)
{
    Index pivot = TreeLinks_1403A6D90(tree, elem)->m_Right;
    Index child = TreeLinks_1403A6D90(tree, pivot)->m_Left;
    tree->m_pElements[elem].m_Right = child;
    if (TreeLinks_1403A6D90(tree, pivot)->m_Left != Invalid)
    {
        Index childIndex = TreeLinks_1403A6D90(tree, pivot)->m_Left;
        tree->m_pElements[childIndex].m_Parent = elem;
    }
    if (pivot != Invalid)
    {
        Index parent = TreeLinks_1403A6D90(tree, elem)->m_Parent;
        tree->m_pElements[pivot].m_Parent = parent;
    }

    if (elem != tree->m_Root)
    {
        if (TreeLinks_1403A6D90(tree, TreeLinks_1403A6D90(tree, elem)->m_Parent)->m_Left == elem)
            tree->m_pElements[TreeLinks_1403A6D90(tree, elem)->m_Parent].m_Left = pivot;
        else
            tree->m_pElements[TreeLinks_1403A6D90(tree, elem)->m_Parent].m_Right = pivot;
    }
    else
        tree->m_Root = pivot;

    tree->m_pElements[pivot].m_Left = elem;
    if (elem != Invalid)
        tree->m_pElements[elem].m_Parent = pivot;
}

// @decomp va=0x1403a7540 symbol=RotateRight_1403A7540 status=cleaned name=RotateRight subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RotateRight_1403A7540(Tree* tree, Index elem)
{
    Index pivot = TreeLinks_1403A6D90(tree, elem)->m_Left;
    Index child = TreeLinks_1403A6D90(tree, pivot)->m_Right;
    tree->m_pElements[elem].m_Left = child;
    if (TreeLinks_1403A6D90(tree, pivot)->m_Right != Invalid)
    {
        Index childIndex = TreeLinks_1403A6D90(tree, pivot)->m_Right;
        tree->m_pElements[childIndex].m_Parent = elem;
    }
    if (pivot != Invalid)
    {
        Index parent = TreeLinks_1403A6D90(tree, elem)->m_Parent;
        tree->m_pElements[pivot].m_Parent = parent;
    }

    if (elem != tree->m_Root)
    {
        if (TreeLinks_1403A6D90(tree, TreeLinks_1403A6D90(tree, elem)->m_Parent)->m_Right == elem)
            tree->m_pElements[TreeLinks_1403A6D90(tree, elem)->m_Parent].m_Right = pivot;
        else
            tree->m_pElements[TreeLinks_1403A6D90(tree, elem)->m_Parent].m_Left = pivot;
    }
    else
        tree->m_Root = pivot;

    tree->m_pElements[pivot].m_Right = elem;
    if (elem != Invalid)
        tree->m_pElements[elem].m_Parent = pivot;
}
