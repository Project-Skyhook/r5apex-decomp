// Source Engine networksystem: RemoveSpatialNode implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node
{
    byte bounds[0x20];
    u64 data;
    byte pad[6];
    u16 parent;
    byte childData[6];
    u16 branch;
    byte remainder[8];
};

struct Branch
{
    byte bounds[0x6c];
    long children;
    byte remainder[0x10];
};

struct Tree
{
    byte reserved[0x20];
    Node* nodes;
    Branch* branches;
    byte pad[0x18];
    u16 root;
};

extern "C" u16 DetachSpatialNode_1402EE8C0(Tree*, u16);
extern "C" void FreeSlot_140436450(Tree*, u16);
}

// @decomp va=0x1402ee9d0 symbol=RemoveSpatialNode_1402EE9D0 status=cleaned name=RemoveSpatialNode subsys=network
extern "C" DECOMP_NOINLINE void RemoveSpatialNode_1402EE9D0(Tree* tree, u16 index)
{
    Node& node = tree->nodes[index];
    if (node.data)
    {
        size_t branch = node.branch;
        tree->branches[branch >> 2].children &= ~(1u << (branch & 3));
        if (node.parent)
            FreeSlot_140436450(tree, DetachSpatialNode_1402EE8C0(tree, index));
        else
            tree->root = 0;
    }
    FreeSlot_140436450(tree, index);
}

