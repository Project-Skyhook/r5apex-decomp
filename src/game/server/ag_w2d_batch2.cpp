// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2D server_and_world (< 400 B) exact matches batch 2: rating grid, fraction query, and precache.

#include "tier0/platform.h"

namespace AgW2DBatch2
{

struct Vec3
{
    float x;
    float y;
    float z;
};

struct RateGrid
{
    u8 m_data[0x1800];
};

struct ConVarPtr
{
    u8 pad00[0x6C];
    s32 m_nVal;
};

extern "C"
{
    extern u8 g_bRatingsStarted_14D4ECC63;
    extern u8* g_pRatingEnt_14D4ECCC8;
    extern ConVarPtr* g_pPrecacheCvar_14231B898;
    extern u8 g_bAllowPrecache_14D4E6F1B;
    extern u32 g_dwMainThread_1641E443C;
    extern void* g_pEngineServer_14D4EC388;

    u32 (__stdcall *__imp_GetCurrentThreadId_141296978)();
    void Warning_1408DDB70(const char* fmt, ...);
    void CalcAbsOrigin_140D00790(u8* ent);
    void BuildRateGrid_140E17130(Vec3* origin, RateGrid* outGrid);
    void RatePos_140E185E0(u8* slot, Vec3* origin, s32 a, s32 b, bool isCurrent, float dist);
    float Sub_cc5940_140CC5940(u8* self, void* target, s32 idx);
    float Sub_b4cbf0_140B4CBF0(u8* self, void* target, s32 idx);
    void PrecacheModelPost_140CFD4C0(s32 idx);
}

// @decomp va=0x140e18880 size=214 status=cleaned symbol=RatePosGrid_140E18880
extern "C" DECOMP_NOINLINE void RatePosGrid_140E18880(u8* self, s32 a, s32 slotIdx, float dist)
{
    if (!g_bRatingsStarted_14D4ECC63)
        Warning_1408DDB70("Must start ratings");
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    struct { u8 pad[0x10]; RateGrid g; } wrap;
    BuildRateGrid_140E17130(reinterpret_cast<Vec3*>(self + 0x450), &wrap.g);
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(self);
    s64 i = slotIdx;
    bool isCurrent = (g_pRatingEnt_14D4ECCC8 == self);
    RatePos_140E185E0(wrap.g.m_data + i * 0x30, reinterpret_cast<Vec3*>(self + 0x450), a, slotIdx, isCurrent, dist);
}

// @decomp va=0x140cc59d0 size=130 status=cleaned symbol=GetTargetFraction_140CC59D0
extern "C" DECOMP_NOINLINE float GetTargetFraction_140CC59D0(u8* self, void* target, s32 idx)
{
    if (!target)
        return 0.0f;
    using CheckFn = bool (__fastcall*)(u8*);
    if ((*reinterpret_cast<CheckFn**>(self))[0x3C0 / 8](self))
        return 0.0f;
    float denom = Sub_cc5940_140CC5940(self, target, idx);
    if (denom > 0.0f)
        return Sub_b4cbf0_140B4CBF0(self, target, idx) / denom;
    return 0.0f;
}

// @decomp va=0x140cfdcc0 size=148 status=cleaned symbol=PrecacheModelByName_140CFDCC0
extern "C" DECOMP_NOINLINE s32 PrecacheModelByName_140CFDCC0(const char* name)
{
    if (!name || !name[0])
        return -1;
    using IsPrecachedFn = bool (__fastcall*)(void*, const char*);
    if (!(*reinterpret_cast<IsPrecachedFn**>(g_pEngineServer_14D4EC388))[0x40 / 8](g_pEngineServer_14D4EC388, name))
    {
        if (!g_bAllowPrecache_14D4E6F1B && g_pPrecacheCvar_14231B898->m_nVal != 0)
        {
            Warning_1408DDB70(
                "Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load",
                name, "PrecacheModel", name);
        }
        if (__imp_GetCurrentThreadId_141296978() != g_dwMainThread_1641E443C)
            return -1;
    }
    using PrecacheFn = s32 (__fastcall*)(void*, const char*);
    s32 idx = (*reinterpret_cast<PrecacheFn**>(g_pEngineServer_14D4EC388))[0x38 / 8](g_pEngineServer_14D4EC388, name);
    if (idx != -1)
        PrecacheModelPost_140CFD4C0(idx);
    return idx;
}

} // namespace AgW2DBatch2