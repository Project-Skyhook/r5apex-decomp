#include "tier0/platform.h"

namespace ServerIndex140E7E3D0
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
extern Node* At_140E7E3D0(Tree*, u16);
}
using namespace ServerIndex140E7E3D0;

// @decomp va=0x140e5bbc0 symbol=FindIndex_140E5BBC0 status=cleaned name=FindIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindIndex_140E5BBC0(Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140E7E3D0(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140E7E3D0(self, i)->right;
        else
            break;
    }
    return i;
}
