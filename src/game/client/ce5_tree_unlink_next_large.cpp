#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: TreeUnlink.
// ---------------------------------------------------------------------------

namespace ClientTreeLinks
{
struct Node
{
    u16 left, right, parent, color;
    byte value[24];
};
struct Tree
{
    void* compare;
    Node* nodes;
    byte storage[16];
    u16 root;
};
constexpr u16 Invalid = 0xffff;

extern "C" const Node* Links_1407B6C50(Tree*, u16);
extern "C" void RemoveRebalance_1407B6D00(Tree*, u16);

static FORCEINLINE void Set_parent(Tree* tree, u16 index, u16 value)
{
    reinterpret_cast<Node*>(index * sizeof(Node) + reinterpret_cast<byte*>(tree->nodes))->parent = value;
}
static FORCEINLINE void Set_right(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].right = value;
}
static FORCEINLINE void Set_left(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].left = value;
}
static FORCEINLINE void Set_color(Tree* tree, u16 index, u16 value)
{
    tree->nodes[index].color = value;
}

static FORCEINLINE void ReplaceChild(Tree* tree, u16 oldIndex, u16 newIndex)
{
    if (oldIndex != tree->root)
    {
        if (Links_1407B6C50(tree, Links_1407B6C50(tree, oldIndex)->parent)->left == oldIndex)
            tree->nodes[Links_1407B6C50(tree, oldIndex)->parent].left = newIndex;
        else
            tree->nodes[Links_1407B6C50(tree, oldIndex)->parent].right = newIndex;
    }
    else
        tree->root = newIndex;
}

// @decomp va=0x1407b4570 symbol=TreeUnlink_1407B4570 status=cleaned name=TreeUnlink subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeUnlink_1407B4570(Tree* tree, u16 index)
{
    if (index == Invalid)
        return;

    u16 successor;
    if (Links_1407B6C50(tree, index)->left == Invalid || Links_1407B6C50(tree, index)->right == Invalid)
        successor = index;
    else
    {
        successor = Links_1407B6C50(tree, index)->right;
        while (Links_1407B6C50(tree, successor)->left != Invalid)
            successor = Links_1407B6C50(tree, successor)->left;
    }

    u16 child = Links_1407B6C50(tree, successor)->left != Invalid
        ? Links_1407B6C50(tree, successor)->left : Links_1407B6C50(tree, successor)->right;
    if (child != Invalid)
        Set_parent(tree, child, Links_1407B6C50(tree, successor)->parent);
    ReplaceChild(tree, successor, child);

    u16 color = Links_1407B6C50(tree, successor)->color;
    if (successor != index)
    {
        Set_parent(tree, successor, Links_1407B6C50(tree, index)->parent);
        Set_right(tree, successor, Links_1407B6C50(tree, index)->right);
        Set_left(tree, successor, Links_1407B6C50(tree, index)->left);
        ReplaceChild(tree, index, successor);
        if (Links_1407B6C50(tree, successor)->left != Invalid)
            tree->nodes[Links_1407B6C50(tree, successor)->left].parent = successor;
        if (Links_1407B6C50(tree, successor)->right != Invalid)
            {
            u64 offset = sizeof(Node) * Links_1407B6C50(tree, successor)->right;
            auto node = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)) + reinterpret_cast<u64>(tree->nodes));
            node->parent = successor;
        }
        Set_color(tree, successor, Links_1407B6C50(tree, index)->color);
    }

    if (child != Invalid && color == 1)
        RemoveRebalance_1407B6D00(tree, child);
}
}
