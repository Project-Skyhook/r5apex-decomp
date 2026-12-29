#include "tier0/platform.h"

namespace ServerIndex140C8EC40
{
struct Item { unsigned char data[16]; };
struct Node
{
    u16 left, right, parent, color;
    Item item;
};
struct Tree
{
    bool (*less)(const Item&, const Item&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140C8EC40(Tree*, u16);
}
using namespace ServerIndex140C8EC40;

// @decomp va=0x140c7c610 symbol=FindIndex_140C7C610 status=cleaned name=FindIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindIndex_140C7C610(Tree* self, const Item& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140C8EC40(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140C8EC40(self, i)->right;
        else
            break;
    }
    return i;
}
