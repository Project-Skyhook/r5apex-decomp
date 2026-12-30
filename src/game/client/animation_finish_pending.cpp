// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RenderableMethods
{
    void* slots[11];
    void* (*GetModel)(void*);
};

#pragma pack(push, 1)
struct AnimationState
{
    struct Vtbl
    {
        void* pad0[243];
        void (*OnAnimFinish)(AnimationState*, void* hdr, s32 seq, f32 cycle); // +0x798
    }* vtbl;
    u8 pad08[0x08];
    RenderableMethods* m_pRenderable; // +0x10
    u8 pad18[0xac];
    f32 cycle;                         // +0xc4
    u8 padc8[0x960];
    u32 flags;                         // +0xa28
    u8 pad_a2c[2];
    u8 bPending;                       // +0xa2e
    u16 clearPair;                     // +0xa2f
    u8 pad_a31[0xeb];
    u8 bClearFlag;                     // +0xb1c
    u8 pad_b1d[3];
    u32 clearWord;                     // +0xb20
    u8 pad_b24[0x320];
    s32 seq;                           // +0xe44
    u8 pad_e48[0xb8];
    u8 bFinished;                      // +0xf00
    u8 pad_f01[8];
    u8 bLooping;                       // +0xf09
    u8 pad_f0a[0x0e];
    f32 endTime;                       // +0xf18
    u8 pad_f1c[0x1c4];
    void* m_pStudioHdr;                // +0x10e0
};
#pragma pack(pop)
struct Globals { u8 pad00[0x10]; f32 curTime; };
extern "C" Globals* g_pGlobals_14171F448;
extern "C" void Anim_LockStudioHdr_1407CA870(AnimationState*);
extern "C" void* g_pAnimCallback_141723058;
extern "C" void* g_pScriptVM_14D4D9700;
extern "C" void* T13_7D9330(void* self);
struct ScriptArg { void* val; u32 pad; u32 type; };
extern "C" int ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
extern "C" void Ent_Invalidate_1407D7E40(void* self, s32 flags);

static_assert(offsetof(AnimationState, m_pStudioHdr) == 0x10E0, "Studio header offset");
}

// @decomp va=0x1407c31c0 symbol=Anim_FinishPending_1407C31C0 status=cleaned name=FinishPendingAnimation subsys=animation
extern "C" DECOMP_NOINLINE void Anim_FinishPending_1407C31C0(AnimationState* self)
{
    if (!self->bPending)
        return;
    if (!self->bFinished || self->bLooping
        || self->endTime >= g_pGlobals_14171F448->curTime
        || (self->flags & 0x2000u))
    {
        void* cb = g_pAnimCallback_141723058;
        if (cb)
        {
            ScriptArg arg;
            void* entity = T13_7D9330(self);
            arg.type = 0x230000u;
            arg.val = entity;
            ScriptCall_141055BF0(g_pScriptVM_14D4D9700, cb, &arg, 1, 0, 0);
        }
    }
    f32 cycle = self->cycle;
    if (!self->m_pStudioHdr && self->m_pRenderable->GetModel(&self->m_pRenderable))
        Anim_LockStudioHdr_1407CA870(self);
    self->vtbl->OnAnimFinish(self, self->m_pStudioHdr, self->seq, cycle);
    self->clearPair = 0;
    self->clearWord = 0;
    self->bClearFlag = 0;
    self->bPending = 0;
    Ent_Invalidate_1407D7E40(self, 8);
    u32 flags = self->flags;
    _ReadWriteBarrier();
    self->flags = (flags & ~0x4000u) | 0x10u;
}
