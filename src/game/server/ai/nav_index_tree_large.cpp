// Server AI navigation index tree lookup and insertion helpers.
#include "tier0/platform.h"

namespace AINavIndices
{
struct Node
{
    u16 left, right, parent, color;
    int item;
};
struct Tree
{
    bool (*less)(const int&, const int&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140F40760(Tree*, u16);
extern u16 Allocate_140481DE0(Tree*);
extern void Balance_140F42170(Tree*, u16);
}
using namespace AINavIndices;

// @decomp va=0x140f379f0 symbol=AI_FindNavIndex_140F379F0 status=cleaned name=AI_FindNavIndex subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u16 AI_FindNavIndex_140F379F0(Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140F40760(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140F40760(self, i)->right;
        else
            break;
    }
    return i;
}

// @decomp va=0x140f378d0 symbol=AI_InsertNavIndex_140F378D0 status=cleaned name=AI_InsertNavIndex subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u16 AI_InsertNavIndex_140F378D0(Tree* self, const int& key)
{
    u16 parent = 0xffff;
    u16 i = self->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_140F40760(self, i)->left;
            left = true;
        }
        else
        {
            i = At_140F40760(self, i)->right;
            left = false;
        }
    }
    i = Allocate_140481DE0(self);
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
    Balance_140F42170(self, i);
    ++self->count;
    self->nodes[i].item = key;
    return i;
}
