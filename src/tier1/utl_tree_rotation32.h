#pragma once
#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
// Rotations require the pivot child to exist. The Links accessor handles the -1 sentinel.
template<class Tree, class Node, Node* (*Links)(Tree*, int)>
static FORCEINLINE void RotateLeft32(Tree* tree, int elem)
{
    int right = Links(tree, elem)->m_Right;
    int child = Links(tree, right)->m_Left;
    static_cast<volatile Tree*>(tree)->m_pElements[elem].m_Right = child;
    if (Links(tree, right)->m_Left != -1)
        tree->m_pElements[Links(tree, right)->m_Left].m_Parent = elem;

    s64 promoted;
    if (right != -1)
    {
        int oldParent = Links(tree, elem)->m_Parent;
        tree->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != tree->m_Root)
    {
        int left = Links(tree, Links(tree, elem)->m_Parent)->m_Left;
        int parent = Links(tree, elem)->m_Parent;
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

template<class Tree, class Node, Node* (*Links)(Tree*, int)>
static FORCEINLINE void RotateRight32(Tree* tree, int elem)
{
    int left = Links(tree, elem)->m_Left;
    int child = Links(tree, left)->m_Right;
    tree->m_pElements[elem].m_Left = child;
    if (Links(tree, left)->m_Right != -1)
    {
        int childIndex = Links(tree, left)->m_Right;
        tree->m_pElements[childIndex].m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        int oldParent = Links(tree, elem)->m_Parent;
        tree->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != tree->m_Root)
    {
        int right = Links(tree, Links(tree, elem)->m_Parent)->m_Right;
        int parent = Links(tree, elem)->m_Parent;
        Node* nodes = tree->m_pElements;
        if (right == elem)
            nodes[parent].m_Right = left;
        else
            nodes[parent].m_Left = left;
    }
    else
        tree->m_Root = left;
    tree->m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        reinterpret_cast<Node*>(elem * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile Tree*>(tree)->m_pElements))->m_Parent = left;
    }
}
}
