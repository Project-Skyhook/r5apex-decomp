// @decomp-flags /favor:AMD64
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct StudioBodyGroup
{
    u32 pad00;
    s32 numModels; // 0x04
    s32 base;      // 0x08
    u32 pad0c;
};

struct StudioHdr
{
    u8 pad00[0xf0];
    s32 bodypartOffset; // 0xf0
};

struct CStudioHdr
{
    void* pad00;
    StudioHdr* studiohdr; // 0x08
};

struct IRenderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(IRenderable*);
    }* methods;
};

struct AnimBody
{
    u8 pad00[0x10];
    IRenderable renderable; // 0x10
    u8 pad18[0xe38];
    s32 body;               // 0xe50
    u8 padE54[0x28c];
    CStudioHdr* hdr; // 0x10e0
};

extern "C" void Anim_LockStudioHdr_1407CA870(AnimBody* self);
extern "C" void Ent_OnBodyChanged_14061A4D0(AnimBody* self);

}

// @decomp va=0x1407cac60 symbol=Anim_SetBodyGroup_1407CAC60 status=cleaned name=SetBodyGroup subsys=animation
extern "C" DECOMP_NOINLINE void Anim_SetBodyGroup_1407CAC60(AnimBody* self, s32 group, s32 value)
{
    if (!self->hdr)
    {
        if (self->renderable.methods->GetModel(&self->renderable))
            Anim_LockStudioHdr_1407CA870(self);
    }
    StudioHdr* shdr = self->hdr->studiohdr;
    StudioBodyGroup* bg = reinterpret_cast<StudioBodyGroup*>(
        reinterpret_cast<u8*>(shdr) + shdr->bodypartOffset) + group;
    s32 oldBody = self->body;
    s32 cur = (oldBody / bg->base) % bg->numModels;
    const u32 delta = (static_cast<u32>(value) - static_cast<u32>(cur)) * static_cast<u32>(bg->base);
    const u64 oldBodyBits = static_cast<u32>(oldBody);
    const auto retained = _mm_cvtsi128_si64(_mm_cvtsi64_si128(oldBodyBits));
    const s32 next = static_cast<s32>(static_cast<u64>(retained) + delta);
    if (next != self->body)
    {
        self->body = next;
        Ent_OnBodyChanged_14061A4D0(self);
    }
}
