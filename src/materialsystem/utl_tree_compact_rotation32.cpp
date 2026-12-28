// @decomp-flags /d2ssa-cfg-hoist- /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 20>* TreeLinks_1403B3190(CUtlRBTree<int, 20>*, int);

// @decomp va=0x1403cbfd0 symbol=RotateLeft_1403CBFD0 status=cleaned name=sub_1403cbfd0 subsys=rendering
extern "C" DECOMP_NOINLINE void RotateLeft_1403CBFD0(CUtlRBTree<int, 20>* tree, int elem)
{
    using Tree = CUtlRBTree<int, 20>;
    using Node = RBNode<int, 20>;
    int right = TreeLinks_1403B3190(tree, elem)->m_Right;
    const size_t offset = elem * sizeof(Node);
    int child = TreeLinks_1403B3190(tree, right)->m_Left;
    reinterpret_cast<Node*>(offset +
        reinterpret_cast<u8*>(static_cast<volatile Tree*>(tree)->m_pElements))->m_Right = child;
    if (TreeLinks_1403B3190(tree, right)->m_Left != -1)
        tree->m_pElements[TreeLinks_1403B3190(tree, right)->m_Left].m_Parent = elem;

    s64 promoted;
    if (right != -1)
    {
        int oldParent = TreeLinks_1403B3190(tree, elem)->m_Parent;
        tree->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != tree->m_Root)
    {
        int left = TreeLinks_1403B3190(tree, TreeLinks_1403B3190(tree, elem)->m_Parent)->m_Left;
        int parent = TreeLinks_1403B3190(tree, elem)->m_Parent;
        Node* nodes = tree->m_pElements;
        if (left == elem)
            nodes[parent].m_Left = right;
        else
            nodes[parent].m_Right = right;
    }
    else
        tree->m_Root = right;
    tree->m_pElements[promoted].m_Left = elem;
    if (elem != -1)
        tree->m_pElements[elem].m_Parent = right;
}

// @decomp va=0x1403cc0f0 symbol=RotateRight_1403CC0F0 status=cleaned name=sub_1403cc0f0 subsys=rendering
extern "C" DECOMP_NOINLINE void RotateRight_1403CC0F0(CUtlRBTree<int, 20>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 20>, RBNode<int, 20>, TreeLinks_1403B3190>(tree, elem);
}
