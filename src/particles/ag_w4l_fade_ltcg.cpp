// @decomp-ltcg
// Source Engine particles: fade trigger wrapper under LTCG.
#include "tier0/platform.h"

struct FadeCvar_w4l
{
    u8 pad00[0x68];
    f32 floatVal; // +0x68
};

struct FadeObj_w4l
{
    u8 pad00[0x10];
    u8 sub10[0x20]; // +0x10
    f32 weight;     // +0x30
};

extern FadeCvar_w4l* g_pFadeCvar_142394ab8; // 0x142394ab8
extern "C" void __fastcall Fade_Commit_140b76e70(FadeObj_w4l* self, f32 target, s32 a, s32 b, s32 z, u8 flag, f32 dur);

static DECOMP_NOINLINE void __fastcall Fade_Blend_Stub_w4l(FadeObj_w4l* self, void* dst, s32 srcAlpha, s32 dstAlpha, s32 deadZ, u8 deadFlag, f32 dur)
{
    (void)deadZ;
    (void)deadFlag;
    Fade_Commit_140b76e70(self, dur, srcAlpha, dstAlpha, (s32)(size_t)dst, 0, dur);
}

extern "C" __declspec(dllexport) void __fastcall Keep_Fade_Blend_w4l(FadeObj_w4l* self, void* dst, s32 srcAlpha, s32 dstAlpha, f32 dur)
{
    Fade_Blend_Stub_w4l(self, dst, srcAlpha, dstAlpha, 0, 0, dur);
}

// @decomp va=0x140b37d60 symbol=Particles_ApplyFade_140B37D60 status=cleaned name=sub_140b37d60 subsys=particles
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall Particles_ApplyFade_140B37D60(FadeObj_w4l* self, void* arg)
{
    f32 dur = g_pFadeCvar_142394ab8->floatVal;
    Fade_Blend_Stub_w4l(self, self->sub10, 0, 0xff, 0, 0, dur);
    if (self->weight < 1.0f)
        Fade_Blend_Stub_w4l(reinterpret_cast<FadeObj_w4l*>(self->sub10), arg, 0xff, 0, 0, 0, dur);
    Fade_Commit_140b76e70(self, 2.0f, 0, 0xff, 0, 1, dur);
}
