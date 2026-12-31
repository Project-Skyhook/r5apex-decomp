#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct BoundsNode
{
    Vector4D mins;
    Vector4D maxs;
    byte pad20[0x16];
    u16 parent;
    byte pad38[8];
};
struct NodeBatch
{
    float mins[3][4];
    float maxs[3][4];
    byte pad60[8];
    int flags, mask;
    int left, right;
    byte reserved[8];
};
struct ChildPair { byte pad[48]; u16 left, right; };
struct Tree { byte pad[32]; BoundsNode* nodes; NodeBatch* branches; };
static_assert(sizeof(BoundsNode) == 64, "BoundsNode");
static_assert(sizeof(NodeBatch) == 128, "NodeBatch");

static FORCEINLINE void PackLowerBounds(float out[3][4], const Vector4D& a, const Vector4D& b, const Vector4D& c, const Vector4D& d)
{
    __m128 ab = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&a.x)));
    __m128 cd = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&c.x)));
    ab = _mm_loadh_pi(ab, reinterpret_cast<const __m64*>(&b.x));
    cd = _mm_loadh_pi(cd, reinterpret_cast<const __m64*>(&d.x));
    auto x = _mm_shuffle_ps(ab, cd, 0x88);
    ab = _mm_shuffle_ps(ab, cd, 0xdd);
    memcpy(out[1], &ab, sizeof(ab));
    memcpy(out[0], &x, sizeof(x));
    _mm_storeu_ps(out[2], _mm_setr_ps(a.z, b.z, c.z, d.z));
}

static FORCEINLINE void PackUpperBounds(float out[3][4], const Vector4D& a, const Vector4D& b, const Vector4D& c, const Vector4D& d)
{
    __m128 cd = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&c.x)));
    __m128 ab = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&a.x)));
    ab = _mm_loadh_pi(ab, reinterpret_cast<const __m64*>(&b.x));
    cd = _mm_loadh_pi(cd, reinterpret_cast<const __m64*>(&d.x));
    auto x = _mm_shuffle_ps(ab, cd, 0x88);
    ab = _mm_shuffle_ps(ab, cd, 0xdd);
    memcpy(out[1], &ab, sizeof(ab));
    memcpy(out[0], &x, sizeof(x));
    _mm_storeu_ps(out[2], _mm_setr_ps(a.z, b.z, c.z, d.z));
}

}

// @decomp va=0x1402ef1b0 symbol=PackBounds_1402EF1B0 status=cleaned name=PackBounds subsys=network
extern "C" DECOMP_NOINLINE void PackBounds_1402EF1B0(NodeBatch* out, const BoundsNode* a, const BoundsNode* b,
    const BoundsNode* c, const BoundsNode* d)
{
    PackLowerBounds(out->mins, a->mins, b->mins, c->mins, d->mins);
    PackUpperBounds(out->maxs, a->maxs, b->maxs, c->maxs, d->maxs);
}

// @decomp va=0x1402ef2e0 symbol=Spatial_LinkChildren status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Spatial_LinkChildren(Tree* tree, const ChildPair* pair, u16 index)
{
    u16 leftIndex = index;
    u16 rightIndex = index;
    rightIndex <<= 2;
    leftIndex <<= 2;
    ++rightIndex;
    BoundsNode* nodes = tree->nodes;
    NodeBatch& branch = tree->branches[index];
    branch.left = pair->left;
    branch.right = pair->right;
    BoundsNode& left = nodes[pair->left];
    BoundsNode& right = nodes[pair->right];
    const auto left0 = left.mins.x;
    const auto right0 = right.mins.x;
    _mm_storeu_ps(branch.mins[0], _mm_unpacklo_ps(_mm_set_ss(left0), _mm_set_ss(right0)));
    const auto left1 = left.mins.y;
    const auto right1 = right.mins.y;
    const auto packed1 = _mm_unpacklo_ps(_mm_set_ss(left1), _mm_set_ss(right1));
    memcpy(branch.mins[1], &packed1, sizeof(packed1));
    const auto left2 = left.mins.z;
    const auto right2 = right.mins.z;
    _mm_storeu_ps(branch.mins[2], _mm_unpacklo_ps(_mm_set_ss(left2), _mm_set_ss(right2)));
    const auto left3 = left.maxs.x;
    const auto right3 = right.maxs.x;
    const auto packed3 = _mm_unpacklo_ps(_mm_set_ss(left3), _mm_set_ss(right3));
    memcpy(branch.maxs[0], &packed3, sizeof(packed3));
    const auto left4 = left.maxs.y;
    const auto right4 = right.maxs.y;
    _mm_storeu_ps(branch.maxs[1], _mm_unpacklo_ps(_mm_set_ss(left4), _mm_set_ss(right4)));
    const auto left5 = left.maxs.z;
    const auto right5 = right.maxs.z;
    const auto packed = _mm_unpacklo_ps(_mm_set_ss(left5), _mm_set_ss(right5));
    branch.flags = 0;
    branch.mask = 3;
    memcpy(branch.maxs[2], &packed, sizeof(packed));
    left.parent = leftIndex;
    right.parent = rightIndex;
}
