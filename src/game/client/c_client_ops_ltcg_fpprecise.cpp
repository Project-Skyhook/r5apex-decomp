// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <cfloat>
#include <intrin.h>

// --- Merged from c_client_ops_ltcg_fpprecise.cpp ---
namespace ag_u0 {
// Client entities (strict FP): player distance checks, smoothstep interpolation,
// entity state transitions, weapon/player ratio query, and frame update dispatch.

namespace AgW1bClientFP
{

struct Globals
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x1c];
    float m_flFrameTime; // +0x30
};

struct PlayerSubVtbl { u8 pad[0x550]; u8* (*AsPlayer)(void*); };
struct PlayerObj { PlayerSubVtbl* vtbl; };

extern "C"
{
    extern Globals* g_pGlobals_14171F448;
    extern u8* g_Entities_16570C5C0;
    extern u8 g_State622_1643F2B60[];
    extern u32 g_Off905_142387E08;

    void Warning_1408DDB70(const char* fmt, ...);
    bool CheckPlayer871_140871A50(void* player, float a, float b, float c);
    void SetState622_1405C5430(void* entry, s32 state, float time);
    void UpdateItem_140608EE0(u8* self, u8 flag, s32 id);
    void UpdateA_140608C60(u8* self);
    void UpdateB_140608BA0(u8* self);
}

} // namespace AgW1bClientFP

using namespace AgW1bClientFP;

// @decomp va=0x1405ddae0 symbol=UpdateTick_1405DDAE0 status=cleaned name=shared_vfunc_5ddae0 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateTick_1405DDAE0(u8* self)
{
    if (g_pGlobals_14171F448->m_flFrameTime > 0.0f)
    {
        s64 idx = *reinterpret_cast<s32*>(self + 0x1a34);
        s32 id = *reinterpret_cast<s32*>(g_Entities_16570C5C0 + idx * 0x1ac8 + 0xda8);
        if (id != -1)
            UpdateItem_140608EE0(self, self[0x19e9], id);
    }
    UpdateA_140608C60(self);
    UpdateB_140608BA0(self);
}

// @decomp va=0x140622ff0 symbol=SetEntityState622_140622FF0 status=cleaned name=sub_140622ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetEntityState622_140622FF0(u8* self, s32 state, float time)
{
    bool isDefault = (time == FLT_MAX);
    if (state == self[0x441] && isDefault)
        return;
    if (state != self[0x441] && isDefault)
        time = g_pGlobals_14171F448->m_flCurTime;
    self[0x441] = static_cast<u8>(state);
    u16 idx = *reinterpret_cast<u16*>(self + 0x742);
    SetState622_1405C5430(g_State622_1643F2B60 + idx * 16, state, time);
}

// @decomp va=0x140857880 symbol=SmoothstepRange_140857880 status=cleaned name=sub_140857880 subsys=client_entities
extern "C" DECOMP_NOINLINE float SmoothstepRange_140857880(float val, float lo, float hi, float outLo, float outHi, float* outT)
{
    if (lo == hi)
    {
        if (val >= hi)
        {
            *outT = 1.0f;
            return outHi;
        }
        *outT = 0.0f;
        return outLo;
    }
    float t = (val - lo) / (hi - lo);
    if (t < 0.0f)
        t = 0.0f;
    else if (t > 1.0f)
        t = 1.0f;
    *outT = t;
    float s = (3.0f - (t + t)) * (t * t);
    return s * (outHi - outLo) + outLo;
}

// @decomp va=0x140871f30 symbol=ValidateAndCheckPlayer_140871F30 status=cleaned name=sub_140871f30 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ValidateAndCheckPlayer_140871F30(PlayerObj* ent, float maxGround, float maxWall, float maxHover)
{
    void* player = ent ? ent->vtbl->AsPlayer(ent) : nullptr;
    if (!player)
    {
        Warning_1408DDB70("Given entity is not a player");
        return false;
    }
    if (maxGround <= 0.0f)
    {
        Warning_1408DDB70("Given maxDistanceFromGround must be greater than zero");
        return false;
    }
    if (maxWall <= 0.0f)
    {
        Warning_1408DDB70("Given maxDistanceFromWall must be greater than zero");
        return false;
    }
    if (maxHover <= 0.0f)
    {
        Warning_1408DDB70("Given maxDistanceFromHoverTank must be greater than zero");
        return false;
    }
    return CheckPlayer871_140871A50(player, maxGround, maxWall, maxHover);
}

// @decomp va=0x1409058b0 symbol=GetRatio905A_1409058B0 status=cleaned name=sub_1409058b0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetRatio905A_1409058B0(PlayerObj* ent)
{
    u8* p = ent ? ent->vtbl->AsPlayer(ent) : nullptr;
    if (!p)
        return 0.0f;
    float denom = *reinterpret_cast<float*>(*reinterpret_cast<u8**>(p + 0x2240) + g_Off905_142387E08);
    if (denom < 0.001f)
        return 0.0f;
    return *reinterpret_cast<float*>(p + 0x2a74) / denom;
}
} // namespace ag_u0

// --- Merged from c_client_ops_ltcg_fpprecise_2.cpp ---
namespace ag_u1 {
// Client highlight fade-in/fade-out helpers (LTCG, /fp:precise).

static __forceinline float ClampMinSS_hf(float minVal, float val)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(minVal), _mm_set_ss(val)));
}

struct GlobalVars_hf
{
    u8 pad00[0x10];
    float curTime;
};

extern "C" {
    extern GlobalVars_hf* g_pGlobals_hf;
    void __cdecl Warning_1408ddb70(const char* fmt, ...);
}

static volatile float g_hlBlendSink_hf;

// Leaf float helper: preserves rdx, r8, r9 (clobbers only rax and xmm0..xmm5).
static DECOMP_NOINLINE float sub_1407d4e20(float alpha, float startTime, float endTime)
{
    float d = endTime - startTime;
    float t = (alpha - startTime) / d;
    if (t < 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    if (alpha < 0.0f)
        return alpha * t - alpha;
    return (1.0f - alpha) * t + alpha;
}

extern "C" __declspec(dllexport) float __keep_hl_blend_hf(float a, float s, float e)
{
    float r = sub_1407d4e20(a, s, e);
    g_hlBlendSink_hf = r;
    return r;
}

// @decomp va=0x140841e50 size=146 status=cleaned symbol=Highlight_StartFadeIn_841e50
extern "C" DECOMP_NOINLINE void Highlight_StartFadeIn_841e50(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 0.0f;
    else
        cur = sub_1407d4e20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = cur;
    float d = ClampMinSS_hf(0.01f, duration);
    *pStart = g_pGlobals_hf->curTime;
    *pEnd = d + g_pGlobals_hf->curTime;
}

// @decomp va=0x140841da0 size=163 status=cleaned symbol=Highlight_StartFadeOut_841da0
extern "C" DECOMP_NOINLINE void Highlight_StartFadeOut_841da0(float duration, float* pAlpha, float* pStart, float* pEnd)
{
    if (duration < 0.0f)
    {
        Warning_1408ddb70("Highlight: fade duration should be positive. Actual value is %g.\n", static_cast<double>(duration));
        return;
    }
    float cur;
    if (*pStart == *pEnd)
        cur = 1.0f;
    else
        cur = sub_1407d4e20(*pAlpha, *pStart, *pEnd) + FLT_EPSILON;
    *pAlpha = -cur;
    float d = ClampMinSS_hf(0.01f, duration);
    *pStart = g_pGlobals_hf->curTime;
    *pEnd = d + g_pGlobals_hf->curTime;
}
} // namespace ag_u1
