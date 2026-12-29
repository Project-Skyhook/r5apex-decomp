// @decomp-ltcg
// Source Engine: Engine core LTCG sound emission wrappers and shadow quality setter.
#include "tier0/platform.h"

extern "C" void __fastcall Engine_EmitSoundTail(void* a, void* b, bool c, f32 d, void* e, void* f, void* g); // 0x14022b700

static DECOMP_NOINLINE void __fastcall Engine_EmitSound_Stub(void* a, void* b, bool c, f32 d, void* e, void* f, void* /*unused7*/, void* g)
{
    Engine_EmitSoundTail(a, b, c, d, e, f, g);
}
extern "C" __declspec(dllexport) void _ltcg_keep_emit_sound_stub(void* a, void* b, bool c, f32 d, void* e, void* f, void* u, void* g)
{
    Engine_EmitSound_Stub(a, b, c, d, e, f, u, g);
}

// =============================================================================
// 0x140204680 CEngineClient::vfunc_223
// =============================================================================
// @decomp va=0x140204680 symbol=CEngineClient_vfunc_223 status=cleaned name=CEngineClient::vfunc_223 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall CEngineClient_vfunc_223(void* /*self*/, void* a, void* b, bool c, f32 d, void* e, void* f, void* g)
{
    Engine_EmitSound_Stub(a, b, c, d, e, f, nullptr, g);
}

// =============================================================================
// 0x1402018e0 CEngineClient::vfunc_0
// =============================================================================
// @decomp va=0x1402018e0 symbol=CEngineClient_vfunc_0 status=cleaned name=CEngineClient::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* __fastcall CEngineClient_vfunc_0(void* /*self*/, void* outBuf, void* a, bool b, f32 c, void* d)
{
    Engine_EmitSound_Stub(a, nullptr, b, c, d, nullptr, nullptr, outBuf);
    return outBuf;
}

// =============================================================================
// 0x1401fd710 Shadow_ApplyQuality
// =============================================================================
struct ConVarF32Shadow
{
    void** vtable;
    u8 pad08[0x60];
    f32 value; // +0x68
};

extern ConVarF32Shadow* g_cvShadowQuality; // 0x141731f88
extern s32 g_ShadowQualityVal;             // 0x14b37bd58
extern f32 g_ShadowQualityCached;          // 0x14b37bf74

// @decomp va=0x1401fd710 symbol=Shadow_ApplyQuality status=cleaned name=sub_1401fd710 subsys=engine_core
extern "C" DECOMP_NOINLINE void __fastcall Shadow_ApplyQuality(s32 quality)
{
    if (quality <= 0)
        quality = 2;
    g_ShadowQualityVal = quality;
    ConVarF32Shadow* cv = g_cvShadowQuality;
    f32 prev = cv->value;
    void** vt = cv->vtable;
    g_ShadowQualityCached = prev;
    typedef void (__fastcall* SetFloatFn)(ConVarF32Shadow*, f32);
    ((SetFloatFn*)vt)[0x78 / 8](cv, 0.0f);
}
