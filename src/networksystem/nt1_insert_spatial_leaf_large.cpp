// Source Engine networksystem: InsertSpatialLeaf implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SpatialNode
{
    byte reserved[0x20];
    u64 mortonCode;
    byte pad28[6];
    u16 parent;
    u16 children[2];
    u16 leafCount;
    u16 boundsIndex;
    byte pad38[8];
};

struct SpatialTree
{
    byte reserved[0x20];
    SpatialNode* nodes;
    byte pad28[0x20];
    u16 root;
};
}

// @decomp va=0x1402ee730 symbol=InsertSpatialLeaf_1402EE730 status=cleaned name=InsertSpatialLeaf subsys=network
extern "C" DECOMP_NOINLINE void InsertSpatialLeaf_1402EE730(SpatialTree* tree, u16 leafIndex, u16 branchIndex)
{
    u16 index = tree->root;
    auto* link = &tree->root;
    if (!index)
    {
        *link = leafIndex;
        return;
    }

    auto* nodes = tree->nodes;
    auto* current = nodes + index;
    auto* leaf = nodes + leafIndex;
    const u64 key = leaf->mortonCode;
    while (current->leafCount != 1)
    {
        const u64 code = current->mortonCode;
        const u64 prefixMask = ~(code ^ (code - 1));
        if ((key ^ code) & prefixMask)
            break;

        unsigned side;
        if ((code & 1) && current->leafCount >= 3)
            side = nodes[current->children[0]].leafCount > nodes[current->children[1]].leafCount;
        else
            side = key >= code;
        link = &current->children[side];
        index = *link;
        current = nodes + index;
    }

    *link = branchIndex;
    const u64 code = current->mortonCode;
    auto* branch = tree->nodes + branchIndex;
    // Set the low bit so the scan always returns a valid split position.
    const u64 difference = (key ^ code) | 1;
    unsigned long bit;
    const unsigned shift = _BitScanReverse64(&bit, difference) ? bit : ~0u;
    const u64 split = 1ull << shift;
    branch->mortonCode = (key | split) & -split;
    branch->leafCount = current->leafCount + 1;
    branch->boundsIndex = 0xffff;
    branch->parent = current->parent;

    branch->children[key >= code] = leafIndex;
    branch->children[key < code] = index;
    current->parent = branchIndex;
    leaf->parent = branchIndex;
}


