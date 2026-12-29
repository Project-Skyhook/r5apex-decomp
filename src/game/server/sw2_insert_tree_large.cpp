// Server insert server tree.
// @decomp-ltcg
// @decomp-flags /volatile:iso
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace EntityTreeBalance
{
using Tree = UtlTree::CUtlRBTree<u16, 32>;
using Node = UtlTree::RBNode<u16, 32>;
extern Tree tree_1423A3740;
static DECOMP_NOINLINE Node* Links_140D28390(Tree*, u16 index)
{
    struct Sentinel : Node
    {
        Sentinel()
        {
            _ReadWriteBarrier();
            m_Left = m_Right = m_Parent = 0xffff;
            m_Tag = 1;
        }
    };
    static Sentinel invalid;
    if (index != 0xffff)
        return &tree_1423A3740.m_pElements[index];
    return &invalid;
}
}
using namespace EntityTreeBalance;

static DECOMP_NOINLINE void RotateLeft_140D29230(Tree*, u16 elem)
{
    auto tree = &tree_1423A3740;
    u16 right = Links_140D28390(tree, elem)->m_Right;
    u16 child = Links_140D28390(tree, right)->m_Left;
    static_cast<volatile Tree*>(tree)->m_pElements[elem].m_Right = child;
    if (Links_140D28390(tree, right)->m_Left != 0xffff)
        tree->m_pElements[Links_140D28390(tree, right)->m_Left].m_Parent = elem;

    s64 promoted;
    if (right != 0xffff)
    {
        u16 oldParent = Links_140D28390(tree, elem)->m_Parent;
        tree->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xffff;

    if (elem != tree->m_Root)
    {
        u16 left = Links_140D28390(tree, Links_140D28390(tree, elem)->m_Parent)->m_Left;
        u16 parent = Links_140D28390(tree, elem)->m_Parent;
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

static DECOMP_NOINLINE void RotateRight_140D29370(Tree*, u16 elem)
{
    auto tree = &tree_1423A3740;
    u16 left = Links_140D28390(tree, elem)->m_Left;
    u16 child = Links_140D28390(tree, left)->m_Right;
    tree->m_pElements[elem].m_Left = child;
    if (Links_140D28390(tree, left)->m_Right != 0xffff)
    {
        u16 childIndex = Links_140D28390(tree, left)->m_Right;
        tree->m_pElements[childIndex].m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xffff)
    {
        u16 oldParent = Links_140D28390(tree, elem)->m_Parent;
        tree->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xffff;

    if (elem != tree->m_Root)
    {
        u16 right = Links_140D28390(tree, Links_140D28390(tree, elem)->m_Parent)->m_Right;
        u16 parent = Links_140D28390(tree, elem)->m_Parent;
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

// @decomp va=0x140d294b0 symbol=InsertServerTree_140D294B0 status=cleaned name=InsertServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void InsertServerTree_140D294B0(Tree*, u16 elem)
{
    auto self = &tree_1423A3740;
    while (elem != Root(self) && Links_140D28390(self, Links_140D28390(self, elem)->m_Parent)->m_Tag == 0)
    {
        u16 parent = Links_140D28390(self, elem)->m_Parent;
        u16 grandparent = Links_140D28390(self, parent)->m_Parent;
        u16 gpLeft = Links_140D28390(self, Links_140D28390(self, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            u16 uncle = Links_140D28390(self, grandparent)->m_Right;
            if (Links_140D28390(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140D28390(self, Links_140D28390(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_140D29230(self, elem);
                    parent = Links_140D28390(self, elem)->m_Parent;
                    grandparent = Links_140D28390(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateRight_140D29370(self, grandparent);
            }
        }
        else
        {
            u16 uncle = Links_140D28390(self, grandparent)->m_Left;
            if (Links_140D28390(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (Links_140D28390(self, Links_140D28390(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_140D29370(self, elem);
                    parent = Links_140D28390(self, elem)->m_Parent;
                    grandparent = Links_140D28390(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotateLeft_140D29230(self, grandparent);
            }
        }
    }
    self->m_pElements[Root(self)].m_Tag = 1;
}
