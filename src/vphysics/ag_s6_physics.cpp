// Source Engine: Physics compact BVH/ledge tree builder.
#include "tier0/platform.h"

// =============================================================================
// 0x1405534b0: CompactTree_BuildNode (230 B)
// =============================================================================
struct CompactNode_5534b0
{
    s32 rightOffset;  // 0x00
    s32 parentOffset; // 0x04
    s32 f08;          // 0x08
    s32 f0c;          // 0x0c
    s32 f10;          // 0x10
    s32 f14;          // 0x14
    u8 b18;           // 0x18
    u8 b19;           // 0x19
    u8 b1a;           // 0x1a
    u8 b1b;           // 0x1b
};
static_assert(sizeof(CompactNode_5534b0) == 0x1c, "CompactNode_5534b0");

struct SrcNode_5534b0
{
    u8 pad0[0x10];
    s32 f10;                    // 0x10
    s32 f14;                    // 0x14
    s32 f18;                    // 0x18
    s32 pad1c;
    s32 f20;                    // 0x20
    u8 b24;                     // 0x24
    u8 b25;                     // 0x25
    u8 b26;                     // 0x26
    u8 pad27;
    CompactNode_5534b0* parent; // 0x28
    SrcNode_5534b0* left;       // 0x30
    SrcNode_5534b0* right;      // 0x38
};

struct CompactBuilder_5534b0
{
    u8 pad0[0xa8];
    CompactNode_5534b0* cursor; // 0xa8
};

// Recursively serializes a physics tree node into a contiguous relative-offset buffer.
// @decomp va=0x1405534b0 symbol=CompactTree_BuildNode status=cleaned name=sub_1405534b0 subsys=physics
extern "C" DECOMP_NOINLINE CompactNode_5534b0* CompactTree_BuildNode(
    CompactBuilder_5534b0* builder, SrcNode_5534b0* src)
{
    CompactNode_5534b0* dst = builder->cursor++;
    dst->f08 = src->f10;
    dst->f0c = src->f14;
    dst->f10 = src->f18;
    dst->f14 = src->f20;
    dst->b18 = src->b24;
    dst->b19 = src->b25;
    dst->b1a = src->b26;
    dst->b1b = 0;

    CompactNode_5534b0* parent = src->parent;
    if (src->left)
    {
        if (parent)
        {
            dst->parentOffset = (s32)((u8*)parent - (u8*)dst);
            src->parent->parentOffset = (s32)((u8*)dst - (u8*)src->parent);
            src->parent->f08 = (src->parent->f08 & ~3) | 1;
        }
        else
        {
            dst->parentOffset = 0;
        }
        CompactTree_BuildNode(builder, src->left);
        CompactNode_5534b0* right = CompactTree_BuildNode(builder, src->right);
        dst->rightOffset = (s32)((u8*)right - (u8*)dst);
        return dst;
    }
    parent->f08 &= ~3;
    dst->parentOffset = (s32)((u8*)src->parent - (u8*)dst);
    dst->rightOffset = 0;
    return dst;
}
