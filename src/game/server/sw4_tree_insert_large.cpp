// Server insert server tree.
// @decomp-ltcg
// @decomp-flags /volatile:iso
#include "tier1/utl_tree_alloc_rebalance.h"

namespace ServerTreeBalance
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
extern Tree tree_1427BCB20;
extern Node* Links_140E7DD00(Tree*, u16);
 }
using namespace ServerTreeBalance;

static DECOMP_NOINLINE void RotateLeft_140E7EF40(Tree*, u16 elem)
{
    auto tree = &tree_1427BCB20;
    u16 right = Links_140E7DD00(tree, elem)->m_Right;
    u16 child = Links_140E7DD00(tree, right)->m_Left;
    static_cast<volatile Tree*>(tree)->m_pElements[elem].m_Right = child;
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
        Node* nodes = tree->m_pElements;
        if (left == elem)
            nodes[parent].m_Left = right;
        else
            nodes[parent].m_Right = right;
    }
    else
        tree->m_Root = right;
    tree->m_pElements[promoted].m_Left = elem;
    if (elem != 0xffff)
        tree->m_pElements[elem].m_Parent = right;
}

static DECOMP_NOINLINE void RotateRight_140E7F0B0(Tree*, u16 elem)
{
    auto tree = &tree_1427BCB20;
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
        Node* nodes = tree->m_pElements;
        if (right == elem)
            nodes[parent].m_Right = left;
        else
            nodes[parent].m_Left = left;
    }
    else
        tree->m_Root = left;
    tree->m_pElements[promoted].m_Right = elem;
    if (elem != 0xffff)
    {
        reinterpret_cast<Node*>(elem * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile Tree*>(tree)->m_pElements))->m_Parent = left;
    }
}
static FORCEINLINE u16 Root(Tree* self)
{
    return u16(*reinterpret_cast<u64*>(&self->m_Root));
}

// @decomp va=0x140e7f220 symbol=InsertServerTree_140E7F220 status=cleaned name=InsertServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void InsertServerTree_140E7F220(Tree*, u16 elem)
{
    auto self = &tree_1427BCB20;
    while (elem != Root(self) && Links_140E7DD00(self, Links_140E7DD00(self, elem)->m_Parent)->m_Tag == 0)
    {
        u16 parent = Links_140E7DD00(self, elem)->m_Parent;
        u16 grandparent = Links_140E7DD00(self, parent)->m_Parent;
        u16 gpLeft = Links_140E7DD00(self, Links_140E7DD00(self, parent)->m_Parent)->m_Left;
        Node* gpNode = Links_140E7DD00(self, grandparent);
        if (gpLeft == parent)
        {
            u16 uncle = gpNode->m_Right;
            if (Links_140E7DD00(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140E7EF40(self, elem);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    grandparent = Links_140E7DD00(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateRight_140E7F0B0(self, grandparent);
            }
        }
        else
        {
            u16 uncle = gpNode->m_Left;
            if (Links_140E7DD00(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140E7F0B0(self, elem);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    grandparent = Links_140E7DD00(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateLeft_140E7EF40(self, grandparent);
            }
        }
    }
    self->m_pElements[Root(self)].m_Tag = 1;
}
