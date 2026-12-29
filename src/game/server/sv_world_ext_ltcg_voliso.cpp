// @decomp-flags /volatile:iso
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include "tier1/utl_tree_alloc_rebalance.h"

// --- Merged from sw2_insert_tree_large.cpp ---
namespace src_u0 {
// Server insert server tree.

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
} // namespace src_u0

// --- Merged from sw2_unlink_tree_large.cpp ---
namespace src_u1 {
// Server unlink server tree.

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
static DECOMP_NOINLINE void RemoveServerTree_140D28430(Tree*, u16 elem)
{
    auto self = &tree_1423A3740;
    const u16 invalid = static_cast<u16>(-1);
    while (elem != self->m_Root && Links_140D28390(self, elem)->m_Tag == 1)
    {
        u16 parent = Links_140D28390(self, elem)->m_Parent;
        u16 left = Links_140D28390(self, parent)->m_Left;
        if (elem == left)
        {
            u16 sibling = Links_140D28390(self, parent)->m_Right;
            if (Links_140D28390(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateLeft_140D29230(self, parent);
                parent = Links_140D28390(self, elem)->m_Parent;
                sibling = Links_140D28390(self, parent)->m_Right;
            }

            if (Links_140D28390(self, Links_140D28390(self, sibling)->m_Left)->m_Tag == 1 &&
                Links_140D28390(self, Links_140D28390(self, sibling)->m_Right)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140D28390(self, Links_140D28390(self, sibling)->m_Right)->m_Tag == 1)
                {
                    u16 inner = Links_140D28390(self, sibling)->m_Left;
                    self->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateRight_140D29370(self, sibling);
                    parent = Links_140D28390(self, elem)->m_Parent;
                    sibling = Links_140D28390(self, parent)->m_Right;
                }

                u16 color = Links_140D28390(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                u16 outer = Links_140D28390(self, sibling)->m_Right;
                self->m_pElements[outer].m_Tag = 1;
                RotateLeft_140D29230(self, parent);
                elem = self->m_Root;
            }
        }
        else
        {
            u16 sibling = Links_140D28390(self, parent)->m_Left;
            if (Links_140D28390(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateRight_140D29370(self, parent);
                parent = Links_140D28390(self, elem)->m_Parent;
                sibling = Links_140D28390(self, parent)->m_Left;
            }

            if (Links_140D28390(self, Links_140D28390(self, sibling)->m_Right)->m_Tag == 1 &&
                Links_140D28390(self, Links_140D28390(self, sibling)->m_Left)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140D28390(self, Links_140D28390(self, sibling)->m_Left)->m_Tag == 1)
                {
                    u16 inner = Links_140D28390(self, sibling)->m_Right;
                    self->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateLeft_140D29230(self, sibling);
                    parent = Links_140D28390(self, elem)->m_Parent;
                    sibling = Links_140D28390(self, parent)->m_Left;
                }

                u16 color = Links_140D28390(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[Links_140D28390(self, sibling)->m_Left].m_Tag = 1;
                RotateRight_140D29370(self, parent);
                elem = self->m_Root;
            }
        }
    }
    self->m_pElements[elem].m_Tag = 1;
}

static FORCEINLINE Node* Links(u16 index)
{
    return Links_140D28390(&tree_1423A3740, index);
}

static FORCEINLINE void Replace(u16 index, u16 replacement)
{
    auto& tree = tree_1423A3740;
    if (index != tree.m_Root)
    {
        if (Links(Links(index)->m_Parent)->m_Left == index)
            tree.m_pElements[Links(index)->m_Parent].m_Left = replacement;
        else
            tree.m_pElements[Links(index)->m_Parent].m_Right = replacement;
    }
    else
        tree.m_Root = replacement;
}

// @decomp va=0x140d27460 symbol=UnlinkServerTree_140D27460 status=cleaned name=UnlinkServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkServerTree_140D27460(Tree*, u16 index)
{
    constexpr u16 invalid = 0xffff;
    if (index == invalid)
        return;

    auto& tree = tree_1423A3740;
    u16 successor;
    if (Links(index)->m_Left == invalid || Links(index)->m_Right == invalid)
        successor = index;
    else
    {
        successor = Links(index)->m_Right;
        while (Links(successor)->m_Left != invalid)
            successor = Links(successor)->m_Left;
    }

    u16 left = Links(successor)->m_Left;
    u16 child = left != invalid ? Links(successor)->m_Left : Links(successor)->m_Right;
    if (child != invalid)
    {
        u16 parent = Links(successor)->m_Parent;
        tree.m_pElements[child].m_Parent = parent;
    }
    Replace(successor, child);

    u16 color = Links(successor)->m_Tag;
    if (successor != index)
    {
        u16 parent = Links(index)->m_Parent;
        tree.m_pElements[successor].m_Parent = parent;
        tree.m_pElements[successor].m_Right = Links(index)->m_Right;
        tree.m_pElements[successor].m_Left = Links(index)->m_Left;
        Replace(index, successor);
        if (Links(successor)->m_Left != invalid)
            tree.m_pElements[Links(successor)->m_Left].m_Parent = successor;
        if (Links(successor)->m_Right != invalid)
            tree.m_pElements[Links(successor)->m_Right].m_Parent = successor;
        tree.m_pElements[successor].m_Tag = Links(index)->m_Tag;
    }
    if (child != invalid && color == 1)
        RemoveServerTree_140D28430(&tree, child);
}
} // namespace src_u1

// --- Merged from sw4_tree_insert_large.cpp ---
namespace src_u2 {
// Server insert server tree.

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
} // namespace src_u2

// --- Merged from sw4_tree_remove_large.cpp ---
namespace src_u3 {
// Server remove server tree.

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
// @decomp va=0x140e7ddb0 symbol=RemoveServerTree_140E7DDB0 status=cleaned name=RemoveServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveServerTree_140E7DDB0(Tree*, u16 elem)
{
    auto self = &tree_1427BCB20;
    const u16 invalid = static_cast<u16>(-1);
    while (elem != self->m_Root && Links_140E7DD00(self, elem)->m_Tag == 1)
    {
        u16 parent = Links_140E7DD00(self, elem)->m_Parent;
        u16 left = Links_140E7DD00(self, parent)->m_Left;
        Node* links = Links_140E7DD00(self, parent);
        if (elem == left)
        {
            u16 sibling = links->m_Right;
            if (Links_140E7DD00(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateLeft_140E7EF40(self, parent);
                parent = Links_140E7DD00(self, elem)->m_Parent;
                sibling = Links_140E7DD00(self, parent)->m_Right;
            }

            if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1 &&
                Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1)
                {
                    u16 inner = Links_140E7DD00(self, sibling)->m_Left;
                    static_cast<volatile Tree*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateRight_140E7F0B0(self, sibling);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    sibling = Links_140E7DD00(self, parent)->m_Right;
                }

                u16 color = Links_140E7DD00(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                u16 outer = Links_140E7DD00(self, sibling)->m_Right;
                self->m_pElements[outer].m_Tag = 1;
                RotateLeft_140E7EF40(self, parent);
                elem = self->m_Root;
            }
        }
        else
        {
            u16 sibling = links->m_Left;
            if (Links_140E7DD00(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateRight_140E7F0B0(self, parent);
                parent = Links_140E7DD00(self, elem)->m_Parent;
                sibling = Links_140E7DD00(self, parent)->m_Left;
            }

            if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1 &&
                Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1)
                {
                    u16 inner = Links_140E7DD00(self, sibling)->m_Right;
                    static_cast<volatile Tree*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateLeft_140E7EF40(self, sibling);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    sibling = Links_140E7DD00(self, parent)->m_Left;
                }

                u16 color = Links_140E7DD00(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[Links_140E7DD00(self, sibling)->m_Left].m_Tag = 1;
                RotateRight_140E7F0B0(self, parent);
                elem = self->m_Root;
            }
        }
    }
    self->m_pElements[elem].m_Tag = 1;
}
} // namespace src_u3

// --- Merged from sw4_tree_unlink_large.cpp ---
namespace src_u4 {
// Server unlink server tree.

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
static DECOMP_NOINLINE void RemoveServerTree_140E7DDB0(Tree*, u16 elem)
{
    auto self = &tree_1427BCB20;
    const u16 invalid = static_cast<u16>(-1);
    while (elem != self->m_Root && Links_140E7DD00(self, elem)->m_Tag == 1)
    {
        u16 parent = Links_140E7DD00(self, elem)->m_Parent;
        u16 left = Links_140E7DD00(self, parent)->m_Left;
        Node* links = Links_140E7DD00(self, parent);
        if (elem == left)
        {
            u16 sibling = links->m_Right;
            if (Links_140E7DD00(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateLeft_140E7EF40(self, parent);
                parent = Links_140E7DD00(self, elem)->m_Parent;
                sibling = Links_140E7DD00(self, parent)->m_Right;
            }

            if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1 &&
                Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1)
                {
                    u16 inner = Links_140E7DD00(self, sibling)->m_Left;
                    static_cast<volatile Tree*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateRight_140E7F0B0(self, sibling);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    sibling = Links_140E7DD00(self, parent)->m_Right;
                }

                u16 color = Links_140E7DD00(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                u16 outer = Links_140E7DD00(self, sibling)->m_Right;
                self->m_pElements[outer].m_Tag = 1;
                RotateLeft_140E7EF40(self, parent);
                elem = self->m_Root;
            }
        }
        else
        {
            u16 sibling = links->m_Left;
            if (Links_140E7DD00(self, sibling)->m_Tag == 0)
            {
                self->m_pElements[sibling].m_Tag = 1;
                self->m_pElements[parent].m_Tag = 0;
                RotateRight_140E7F0B0(self, parent);
                parent = Links_140E7DD00(self, elem)->m_Parent;
                sibling = Links_140E7DD00(self, parent)->m_Left;
            }

            if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Right)->m_Tag == 1 &&
                Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1)
            {
                if (sibling != invalid)
                    self->m_pElements[sibling].m_Tag = 0;
                elem = parent;
            }
            else
            {
                if (Links_140E7DD00(self, Links_140E7DD00(self, sibling)->m_Left)->m_Tag == 1)
                {
                    u16 inner = Links_140E7DD00(self, sibling)->m_Right;
                    static_cast<volatile Tree*>(self)->m_pElements[inner].m_Tag = 1;
                    self->m_pElements[sibling].m_Tag = 0;
                    RotateLeft_140E7EF40(self, sibling);
                    parent = Links_140E7DD00(self, elem)->m_Parent;
                    sibling = Links_140E7DD00(self, parent)->m_Left;
                }

                u16 color = Links_140E7DD00(self, parent)->m_Tag;
                self->m_pElements[sibling].m_Tag = color;
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[Links_140E7DD00(self, sibling)->m_Left].m_Tag = 1;
                RotateRight_140E7F0B0(self, parent);
                elem = self->m_Root;
            }
        }
    }
    self->m_pElements[elem].m_Tag = 1;
}

static FORCEINLINE Node* Links(u16 index)
{
    return Links_140E7DD00(&tree_1427BCB20, index);
}

static FORCEINLINE void Replace(u16 index, u16 replacement)
{
    auto& tree = tree_1427BCB20;
    if (index != tree.m_Root)
    {
        if (Links(Links(index)->m_Parent)->m_Left == index)
            tree.m_pElements[Links(index)->m_Parent].m_Left = replacement;
        else
            tree.m_pElements[Links(index)->m_Parent].m_Right = replacement;
    }
    else
        tree.m_Root = replacement;
}

// @decomp va=0x140e7cb90 symbol=UnlinkServerTree_140E7CB90 status=cleaned name=UnlinkServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkServerTree_140E7CB90(Tree*, u16 index)
{
    constexpr u16 invalid = 0xffff;
    if (index == invalid)
        return;

    auto& tree = tree_1427BCB20;
    u16 successor;
    if (Links(index)->m_Left == invalid || Links(index)->m_Right == invalid)
        successor = index;
    else
    {
        successor = Links(index)->m_Right;
        while (Links(successor)->m_Left != invalid)
            successor = Links(successor)->m_Left;
    }

    u16 left = Links(successor)->m_Left;
    Node* links = Links(successor);
    u16 child = left != invalid ? links->m_Left : links->m_Right;
    if (child != invalid)
    {
        u16 parent = Links(successor)->m_Parent;
        tree.m_pElements[child].m_Parent = parent;
    }
    Replace(successor, child);

    u16 color = Links(successor)->m_Tag;
    if (successor != index)
    {
        u16 parent = Links(index)->m_Parent;
        tree.m_pElements[successor].m_Parent = parent;
        tree.m_pElements[successor].m_Right = Links(index)->m_Right;
        tree.m_pElements[successor].m_Left = Links(index)->m_Left;
        Replace(index, successor);
        if (Links(successor)->m_Left != invalid)
            tree.m_pElements[Links(successor)->m_Left].m_Parent = successor;
        if (Links(successor)->m_Right != invalid)
            tree.m_pElements[Links(successor)->m_Right].m_Parent = successor;
        tree.m_pElements[successor].m_Tag = Links(index)->m_Tag;
    }
    if (child != invalid && color == 1)
        RemoveServerTree_140E7DDB0(&tree, child);
}
} // namespace src_u4
