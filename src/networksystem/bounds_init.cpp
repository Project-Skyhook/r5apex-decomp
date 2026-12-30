#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct BoundsNode
{
    Vector4D mins;
    Vector4D maxs;
    byte pad20[0x16];
    u16 packedIndex;
    byte pad38[8];
};
struct NodeBatch
{
    float mins[3][4];
    float maxs[3][4];
    byte pad60[8];
    u32 start, count;
    u32 indices[4];
};
struct BoundsTree
{
    byte pad00[0x20];
    BoundsNode* nodes;
    NodeBatch* batches;
};
static_assert(sizeof(BoundsNode) == 64, "BoundsNode");
static_assert(sizeof(NodeBatch) == 128, "NodeBatch");

static FORCEINLINE void PackFirst(float out[3][4], const Vector4D& v)
{
    _mm_storeu_ps(out[0], _mm_set_ss(v.x));
    _mm_storeu_ps(out[1], _mm_set_ss(v.y));
    _mm_storeu_ps(out[2], _mm_set_ss(v.z));
}
}

// @decomp va=0x1402ef250 symbol=ClearBoundsBatch_1402EF250 status=cleaned name=ClearBoundsBatch subsys=network
extern "C" DECOMP_NOINLINE void ClearBoundsBatch_1402EF250(BoundsTree* tree, BoundsNode*, u16 index)
{
    NodeBatch& batch = tree->batches[index];
    batch.start = 0;
    batch.count = 0;
}

// @decomp va=0x1402ef270 symbol=InitBoundsBatch_1402EF270 status=cleaned name=InitBoundsBatch subsys=network
extern "C" DECOMP_NOINLINE void InitBoundsBatch_1402EF270(BoundsTree* tree, BoundsNode* node, u16 index)
{
    NodeBatch& batch = tree->batches[index];
    batch.indices[0] = u32(node - tree->nodes);
    PackFirst(batch.mins, node->mins);
    PackFirst(batch.maxs, node->maxs);
    batch.start = 0;
    batch.count = 1;
    node->packedIndex = index * 4;
}
