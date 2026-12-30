#include "mathlib/vmatrix.h"

namespace
{
struct Renderable
{
    struct Methods
    {
        void* slots[16];
        bool (*SetupBones)(Renderable*, matrix3x4_t*, int, int, float);
    }* methods;
};
struct BoneOwner
{
    u8 pad00[0x10];
    Renderable renderable;
    u8 pad18[0xee0 - 0x18];
    matrix3x4_t* bones; // +0xee0
};

struct BoneRemapPair
{
    u16 dst; // +0x00
    u16 src; // +0x02
};

struct BoneCopyCtx
{
    BoneOwner* dst;         // +0x00
    BoneOwner* src;         // +0x08
    u8 pad10[0x08];
    void* target;           // +0x18
    u8 pad20[0x08];
    BoneRemapPair* pairs;   // +0x28
    u8 pad30[0x10];
    s32 pairCount;          // +0x40
};

struct BoneMask
{
    u8 pad00[0x104];
    u32 bits[1]; // +0x104
};

extern "C" void BoneCopy_Prepare_1405B89B0(BoneCopyCtx* ctx, void* context, BoneMask* mask);
}

// @decomp va=0x1405b8d10 symbol=BoneCopy_CopyMasked status=cleaned name=BoneCopy::CopyMasked subsys=physics
extern "C" DECOMP_NOINLINE void BoneCopy_CopyMasked(BoneCopyCtx* self, void* context, BoneMask* mask)
{
    BoneCopy_Prepare_1405B89B0(self, context, mask);
    if (!self->target || !self->pairCount)
        return;

    Renderable* setup = &self->src->renderable;
    setup->methods->SetupBones(setup, nullptr, -1, 0x40000, 0.0f);

    for (s32 i = 0; i < self->pairCount; ++i)
    {
        s32 dstIdx = self->pairs[i].dst;
        if ((mask->bits[dstIdx / 32] & (1u << (dstIdx % 32))) != 0)
        {
            u16 srcIdx = self->pairs[i].src;
            self->dst->bones[static_cast<u32>(dstIdx)] = self->src->bones[srcIdx];
        }
    }
}
