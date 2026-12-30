// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct TexVarVtbl
{
    u8 pad00[0x28];
    s32 (*GetNumAnimationFrames)(void*);
};

struct TexVar
{
    TexVarVtbl* vtbl;
};

struct MatVarVtbl
{
    u8 pad00[0x318];
    u16 (*FindVarIndex)(void*, void*, s32, s32);
    u8 pad320[0x30];
    TexVar* (*GetTextureValue)(void*, u16);
    u8 pad358[0x58];
    void (*SetIntValue)(void*, u16, s32);
};

struct MatVar
{
    MatVarVtbl* vtbl;
};

struct AnimProxyVtbl
{
    u8 pad00[0x30];
    float (*GetStartTime)(void*, void*);
    void (*OnEnd)(void*, void*);
};

struct AnimEntityTexProxy
{
    AnimProxyVtbl* vtbl; // +0x00
    MatVar* mat;         // +0x08
    u16 texVarIdx;       // +0x10
    u16 frameVarIdx;     // +0x12
    float frameRate;     // +0x14
    u8 wrap;             // +0x18
};

struct GlobalVarsPhys
{
    u8 pad00[0x10];
    float curtime;   // +0x10
    u8 pad14[0x1c];
    float frametime; // +0x30
};

extern "C" GlobalVarsPhys* g_pGlobalsPhys_14171F448;
}

// @decomp va=0x1405b48e0 symbol=CAnimatedEntityTextureProxy_OnBind status=cleaned name=CAnimatedEntityTextureProxy::OnBind subsys=physics
extern "C" DECOMP_NOINLINE void CAnimatedEntityTextureProxy_OnBind(AnimEntityTexProxy* self, void* ent)
{
    TexVar* tex = self->mat->vtbl->GetTextureValue(self->mat, self->texVarIdx);
    s32 numFrames = tex->vtbl->GetNumAnimationFrames(tex);
    if (numFrames <= 0)
        return;

    float startTime = self->vtbl->GetStartTime(self, ent);
    GlobalVarsPhys* g = g_pGlobalsPhys_14171F448;
    float elapsed = g->curtime - startTime;
    float clamped = elapsed < 0.0f ? 0.0f : elapsed;
    float prev = elapsed - g->frametime;
    float prevClamped = prev < 0.0f ? 0.0f : prev;
    float fFrame = clamped * self->frameRate;
    float fPrev = prevClamped * self->frameRate;
    s32 frame = (static_cast<s32>(fFrame)) % numFrames;
    s32 prevFrame = (static_cast<s32>(fPrev)) % numFrames;
    if (prevFrame > frame)
    {
        if (self->wrap)
        {
            self->vtbl->OnEnd(self, ent);
        }
        else
        {
            if (static_cast<float>(numFrames) > fPrev)
                self->vtbl->OnEnd(self, ent);
            frame = numFrames - 1;
        }
    }
    self->mat->vtbl->SetIntValue(self->mat, self->frameVarIdx, frame);
}
