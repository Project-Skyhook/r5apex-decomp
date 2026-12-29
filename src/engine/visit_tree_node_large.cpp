// Source Engine: Traverses a tree node recursively and invokes the visitor callback.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Node
{
    float bounds[12];
    unsigned children[4];
};
struct Tree
{
    Node* nodes;
    void* reserved;
    unsigned* leaves;
};
extern "C" void VisitLeaves_1402256C0(void*, Tree*, unsigned*, unsigned);
}

// @decomp va=0x140223dd0 symbol=VisitTreeNode_140223DD0 status=cleaned name=VisitTreeNode subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitTreeNode_140223DD0(void* visitor, Tree* tree, unsigned index)
{
    const Node& node = tree->nodes[index];
    unsigned counts[] = {
        node.children[2] & 15,
        (node.children[2] >> 4) & 15,
        node.children[3] & 15,
        (node.children[3] >> 4) & 15,
    };

    for (int i = 0; i < 4; ++i)
    {
        if ((1u << i) & 15)
        {
            unsigned child = node.children[i] >> 8;
            unsigned count = counts[i];
            if (count == 0)
                VisitTreeNode_140223DD0(visitor, tree, child);
            else if (count != 1)
                VisitLeaves_1402256C0(visitor, tree, tree->leaves + child, count);
        }
    }
}
