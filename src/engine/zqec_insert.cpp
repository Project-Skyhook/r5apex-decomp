// Engine core: inserts an entry into a 16-bit indexed engine tree.
#include "tier0/platform.h"

namespace EngineIndexTree
{
struct Key
{
    int first, second;
    void operator=(const Key &key)
    {
        first = key.first;
        second = key.second;
    }
};
struct Node
{
    u16 left, right, parent, color;
    Key item;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_1402244B0(Tree*, u16);
extern u16 Allocate_1402242E0(Tree*);
extern void Balance_1402260B0(Tree*, u16);
}
using namespace EngineIndexTree;

// @decomp va=0x1402229d0 symbol=InsertEngineIndex_1402229D0 status=cleaned name=InsertEngineIndex subsys=engine_core
extern "C" DECOMP_NOINLINE u16 InsertEngineIndex_1402229D0(Tree* self, const Key& key)
{
    u16 parent = 0xffff;
    u16 i = self->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_1402244B0(self, i)->left;
            left = true;
        }
        else
        {
            i = At_1402244B0(self, i)->right;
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
    Balance_1402260B0(self, i);
    ++self->count;
    self->nodes[i].item = key;
    return i;
}
