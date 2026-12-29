// Server insert server index.
#include "tier0/platform.h"

namespace ServerIndexTree
{
struct Node
{
    u16 left, right, parent, color;
    u64 item;
};
struct Tree
{
    bool (*less)(const u64&, const u64&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140D280E0(Tree*, u16);
extern u16 Allocate_1402242E0(Tree*);
extern void Balance_140D28FF0(Tree*, u16);
}
using namespace ServerIndexTree;

// @decomp va=0x140d10620 symbol=InsertServerIndex_140D10620 status=cleaned name=InsertServerIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 InsertServerIndex_140D10620(Tree* self, const u64& key)
{
    u16 parent = 0xffff;
    u16 i = self->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_140D280E0(self, i)->left;
            left = true;
        }
        else
        {
            i = At_140D280E0(self, i)->right;
            left = false;
        }
    }
    i = Allocate_1402242E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            self->nodes[parent].left = i;
        else
            self->nodes[parent].right = i;
    }
    else
        self->root = i;
    Balance_140D28FF0(self, i);
    ++self->count;
    self->nodes[i].item = key;
    return i;
}
