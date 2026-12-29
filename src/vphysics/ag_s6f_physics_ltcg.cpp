// @decomp-ltcg
// Source Engine: Physics fade trigger wrapper under LTCG.
#include "tier0/platform.h"

struct FadeCvar
{
    u8 pad00[0x68];
    f32 floatVal; // +0x68
};

struct FadeObj
{
    u8 pad00[0x10];
    u8 sub10[0x20]; // +0x10
    f32 weight;     // +0x30
};

extern FadeCvar* g_pFadeCvar; // 0x14232dee8
extern "C" void __fastcall Fade_Commit(FadeObj* self, f32 target, s32 a, s32 b, s32 z, u8 flag, f32 dur); // 0x140b76e70

// Non-annotated helper mirroring the retail LTCG debug-blend callee (0x140d6e830) whose 5th/6th stack args are unused.
static DECOMP_NOINLINE void __fastcall Fade_Blend_Stub(FadeObj* self, void* dst, s32 srcAlpha, s32 dstAlpha, s32 deadZ, u8 deadFlag, f32 dur)
{
    (void)deadZ;
    (void)deadFlag;
    Fade_Commit(self, dur, srcAlpha, dstAlpha, (s32)(size_t)dst, 0, dur);
}

// External anchor preserving the parameter layout of Fade_Blend_Stub under LTCG.
extern "C" __declspec(dllexport) void __fastcall Keep_Fade_Blend(FadeObj* self, void* dst, s32 srcAlpha, s32 dstAlpha, f32 dur)
{
    Fade_Blend_Stub(self, dst, srcAlpha, dstAlpha, 0, 0, dur);
}

// @decomp va=0x1405a9ca0 symbol=Phys_ApplyFade status=cleaned name=Phys_ApplyFade subsys=physics
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall Phys_ApplyFade(FadeObj* self, void* arg)
{
    f32 dur = g_pFadeCvar->floatVal;
    Fade_Blend_Stub(self, self->sub10, 0, 0xff, 0, 0, dur);
    if (self->weight < 1.0f)
        Fade_Blend_Stub(reinterpret_cast<FadeObj*>(self->sub10), arg, 0xff, 0, 0, 0, dur);
    Fade_Commit(self, 2.0f, 0, 0xff, 0, 1, dur);
}
