// Source Engine networksystem: counts and visits nodes during network tree traversal.
#include "tier0/platform.h"

namespace TreeWalk
{
struct Node
{
    byte bounds[48];
    unsigned children[4];
};
struct Tree
{
    Node* nodes;
    u64 reserved;
    unsigned* leaves;
};
extern "C" void CountLeaf_1402EC8E0(unsigned*, Tree*, unsigned*, unsigned);
extern "C" void VisitLeaf_1402EC9C0(void*, Tree*, unsigned*, unsigned);
}
using namespace TreeWalk;

// @decomp va=0x1402ec720 symbol=CountTree_1402EC720 status=cleaned name=CountTree subsys=network
extern "C" DECOMP_NOINLINE void CountTree_1402EC720(unsigned* count, Tree* tree, unsigned index)
{
    Node* node = &tree->nodes[index];
    unsigned types[4] = {
        node->children[2] & 15, (node->children[2] >> 4) & 15,
        node->children[3] & 15, (node->children[3] >> 4) & 15
    };
    for (int i = 0; i < 4; ++i)
    {
        if (!(15 & (1 << i)))
            continue;
        unsigned child = node->children[i] >> 8;
        unsigned type = types[i];
        if (type == 0)
            CountTree_1402EC720(count, tree, child);
        else if (type != 1)
            CountLeaf_1402EC8E0(count, tree, tree->leaves + child, type);
    }
}

// @decomp va=0x1402ec800 symbol=VisitTree_1402EC800 status=cleaned name=VisitTree subsys=network
extern "C" DECOMP_NOINLINE void VisitTree_1402EC800(void* visitor, Tree* tree, unsigned index)
{
    Node* node = &tree->nodes[index];
    unsigned types[4] = {
        node->children[2] & 15, (node->children[2] >> 4) & 15,
        node->children[3] & 15, (node->children[3] >> 4) & 15
    };
    for (int i = 0; i < 4; ++i)
    {
        if (!(15 & (1 << i)))
            continue;
        unsigned child = node->children[i] >> 8;
        unsigned type = types[i];
        if (type == 0)
            VisitTree_1402EC800(visitor, tree, child);
        else if (type != 1)
            VisitLeaf_1402EC9C0(visitor, tree, tree->leaves + child, type);
    }
}
