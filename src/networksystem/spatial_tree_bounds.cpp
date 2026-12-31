// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>

namespace
{
struct Node
{
    float mins[4];
    float maxs[4];
    u64 data;
    u32 flags;
    u16 layers;
    u16 parent;
    u16 left;
    u16 right;
    u16 count;
    byte remainder[0xa];
};

struct Tree
{
    byte reserved[0x20];
    Node* nodes;
    byte pad[0x20];
    u16 root;
};
static_assert(sizeof(Node) == 0x40, "Spatial node stride");
}

// @decomp va=0x1402ee660 symbol=UpdateSpatialBounds_1402EE660 linkage=internal status=cleaned name=sub_1402ee660 subsys=network
extern "C" {
static DECOMP_NOINLINE void UpdateSpatialBounds_1402EE660(Tree* tree, Node* node)
{
    u16 index = node->parent;
    while (index)
    {
        auto* nodes = tree->nodes;
        auto& parent = nodes[index];
        const auto& left = nodes[parent.left];
        const auto& right = nodes[parent.right];
        const __m128 mins = _mm_min_ps(_mm_loadu_ps(left.mins), _mm_load_ps(right.mins));
        const __m128 maxs = _mm_max_ps(_mm_loadu_ps(left.maxs), _mm_load_ps(right.maxs));
        _mm_storeu_ps(parent.mins, mins);
        _mm_storeu_ps(parent.maxs, maxs);
        const __m128 widths = _mm_sub_ps(maxs, mins);
        const __m128 height = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(widths), 0x55));
        const __m128 depth = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(widths), 0xaa));
        const __m128 area = _mm_add_ps(_mm_mul_ps(_mm_add_ps(height, widths), depth), _mm_mul_ps(height, widths));
        const float extent = _mm_cvtss_f32(area);
        const auto bounded = _mm_max_ss(_mm_set_ss(FLT_EPSILON), _mm_set_ss(extent));
        parent.mins[3] = _mm_cvtss_f32(bounded);
        parent.flags = right.flags | left.flags;
        parent.layers = right.layers | left.layers;
        parent.count = right.count + left.count;
        index = parent.parent;
    }
}

}

// @decomp va=0x1402ee8c0 symbol=DetachSpatialNode_1402EE8C0 status=cleaned name=sub_1402ee8c0 subsys=network
extern "C" DECOMP_NOINLINE u16 DetachSpatialNode_1402EE8C0(Tree* tree, u16 index)
{
    Node* nodes = tree->nodes;
    const u16 parentIndex = nodes[index].parent;
    const Node& parent = nodes[parentIndex];
    const size_t siblingOffset = parent.left == index ? offsetof(Node, right) : offsetof(Node, left);
    const u16 siblingIndex = *reinterpret_cast<const u16*>(
        reinterpret_cast<const byte*>(&parent) + siblingOffset);
    const u16 grandparentIndex = parent.parent;
    Node* sibling = &nodes[siblingIndex];

    if (grandparentIndex)
    {
        auto& grandparent = nodes[grandparentIndex];
        const size_t childOffset = grandparent.right == parentIndex ? offsetof(Node, right) : offsetof(Node, left);
        _ReadWriteBarrier();
        *reinterpret_cast<u16*>(reinterpret_cast<byte*>(&grandparent) + childOffset) = siblingIndex;
        sibling->parent = grandparentIndex;
        UpdateSpatialBounds_1402EE660(tree, sibling);
    }
    else
    {
        tree->root = siblingIndex;
        sibling->parent = 0;
    }

    return parentIndex;
}
