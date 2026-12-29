// Source Engine vgui: FindTreeItem implementation.
#include "tier0/platform.h"

namespace VGuiTreeSearch
{
    struct Node
    {
        u16 left, right, parent, color;
        int item;
        u32 pad[2];
    };
    struct Tree
    {
        bool (*less)(const int&, const int&);
        Node* nodes;
        u8 capacity;
        u8 pad[15];
        u16 root;
    };
    extern "C" Node* RBTree_Links_14052e2c0(Tree*, u16);
}

// @decomp va=0x14052d0c0 symbol=FindTreeItem_14052D0C0 status=cleaned name=FindTreeItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 FindTreeItem_14052D0C0(VGuiTreeSearch::Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = VGuiTreeSearch::RBTree_Links_14052e2c0(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = VGuiTreeSearch::RBTree_Links_14052e2c0(self, i)->right;
        else
            break;
    }
    return i;
}
