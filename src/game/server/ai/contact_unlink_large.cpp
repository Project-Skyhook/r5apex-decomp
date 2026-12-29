// @decomp-flags /volatile:iso
// Server AI contact tree node unlinking helper.
#include "tier0/platform.h"

namespace ContactTree
{
struct Node
{
    byte left, right, parent, color;
    byte data[20];
};
struct Tree
{
    void* less;
    Node* nodes;
    byte pad[16];
    byte root;
};
constexpr byte invalid = 0xff;
extern Node* At_140F3F8A0(Tree*, byte);
extern void Rebalance_140F3F930(Tree*, byte);

static FORCEINLINE void Replace(Tree* tree, byte from, byte to)
{
    if (from != tree->root)
    {
        byte left = At_140F3F8A0(tree, At_140F3F8A0(tree, from)->parent)->left;
        byte parent = At_140F3F8A0(tree, from)->parent;
        if (left == from)
            tree->nodes[parent].left = to;
        else
            tree->nodes[parent].right = to;
    }
    else
        tree->root = to;
}
}
using namespace ContactTree;

// @decomp va=0x140f3e420 symbol=AI_UnlinkContact_140F3E420 status=cleaned name=AI_UnlinkContact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_UnlinkContact_140F3E420(Tree* self, byte index)
{
    if (index == invalid)
        return;

    // When both children exist, the in-order successor takes over this position.
    byte removed;
    if (At_140F3F8A0(self, index)->left == invalid || At_140F3F8A0(self, index)->right == invalid)
        removed = index;
    else
    {
        removed = At_140F3F8A0(self, index)->right;
        while (At_140F3F8A0(self, removed)->left != invalid)
            removed = At_140F3F8A0(self, removed)->left;
    }

    byte child = At_140F3F8A0(self, removed)->left != invalid ?
        At_140F3F8A0(self, removed)->left : At_140F3F8A0(self, removed)->right;
    if (child != invalid)
    {
        byte parent = At_140F3F8A0(self, removed)->parent;
        self->nodes[child].parent = parent;
    }
    Replace(self, removed, child);
    byte color = At_140F3F8A0(self, removed)->color;
    if (removed != index)
    {
        byte oldParent = At_140F3F8A0(self, index)->parent;
        self->nodes[removed].parent = oldParent;
        byte oldRight = At_140F3F8A0(self, index)->right;
        self->nodes[removed].right = oldRight;
        byte oldLeft = At_140F3F8A0(self, index)->left;
        self->nodes[removed].left = oldLeft;
        Replace(self, index, removed);
        if (At_140F3F8A0(self, removed)->left != invalid)
            static_cast<volatile Tree*>(self)->nodes[At_140F3F8A0(self, removed)->left].parent = removed;
        if (At_140F3F8A0(self, removed)->right != invalid)
            static_cast<volatile Tree*>(self)->nodes[At_140F3F8A0(self, removed)->right].parent = removed;
        byte oldColor = At_140F3F8A0(self, index)->color;
        self->nodes[removed].color = oldColor;
    }
    if (child != invalid && color == 1)
        Rebalance_140F3F930(self, child);
}
