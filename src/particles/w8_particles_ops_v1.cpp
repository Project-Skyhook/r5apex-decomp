// Pure-leaf particle operator initialization (vfunc_1) and emitter helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <xmmintrin.h>
#include <math.h>

extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourNegMax_14130d850;
extern const __m128 g_FourPosMax_14130d8e0;
extern const f32 g_flMinNormalizeLen_163fea524;
extern const f32 g_flRandomTable_14131bd50[];
extern const u64 g_FadeOutDispatch_1414d1cb0[];
extern const u64 g_FadeOutDispatchHalf_1414d1cb8[];
}

static FORCEINLINE __m128 FourRecip_V1(f32 x)
{
    __m128 v = _mm_set1_ps(x);
    __m128 r = _mm_rcp_ps(v);
    return _mm_sub_ps(_mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), v)), g_FourTwos_14130c860);
}

static FORCEINLINE s32 ClampIntV1(s32 x, s32 lo, s32 hi)
{
    if (x > hi) return hi;
    if (x < lo) return lo;
    return x;
}

static FORCEINLINE f32 ClampFloatV1(f32 x, f32 lo, f32 hi)
{
    if (x < lo) return lo;
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(hi), _mm_set_ss(x)));
}

static FORCEINLINE void NormalizeVecV1(f32* pVec)
{
    f32 x = pVec[0];
    f32 y = pVec[1];
    f32 z = pVec[2];
    f32 len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    __m128 d = _mm_max_ss(_mm_set_ss(len), _mm_set_ss(g_flMinNormalizeLen_163fea524));
    f32 inv = 1.0f / _mm_cvtss_f32(d);
    pVec[0] = x * inv;
    pVec[1] = y * inv;
    pVec[2] = z * inv;
}

struct CParticleDefV1
{
    u8 _pad00[0xe0];
    s32 m_nMaxParticles; // +0xe0
};

struct CParticleCollV1
{
    u8 _pad00[0x700];
    u32 m_nRandState;    // +0x700
    u32 m_nRandSeed;     // +0x704
};

struct CEmitStateV1
{
    s32 m_nTotalToEmit;  // +0x00
    s32 m_nRemaining;    // +0x04
    u8 m_bEmitting;      // +0x08
    u8 _pad09[0x03];
    f32 m_flTime;        // +0x0c
    f32 m_flStartTime;   // +0x10
    u8 m_bStarted;       // +0x14
};

// @decomp va=0x140ac0320 symbol=CINIT_RemapCPDirToRot_Init status=cleaned name=C_INIT_RemapInitialCPDirectionToRotation::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void CINIT_RemapCPDirToRot_Init(u8* pSelf)
{
    s32 nAxis = *reinterpret_cast<s32*>(pSelf + 0x80);
    if (nAxis > 2) nAxis = 2;
    nAxis = nAxis > 0 ? nAxis : 0;
    *reinterpret_cast<s32*>(pSelf + 0x80) = nAxis;
    if (nAxis == 0)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 1;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 0;
    }
    else if (nAxis == 1)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 2;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 0;
    }
    else if (nAxis == 2)
    {
        *reinterpret_cast<s32*>(pSelf + 0x8c) = 2;
        *reinterpret_cast<s32*>(pSelf + 0x90) = 1;
    }
}





// @decomp va=0x140ad2850 symbol=COP_RampScalarLinear_Init status=cleaned name=C_OP_RampScalarLinear::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RampScalarLinear_Init(u8* pSelf)
{
    f32* p = reinterpret_cast<f32*>(pSelf);
    u8 bActive = (p[0x7c / 4] != 0.0f || p[0x80 / 4] != 0.0f || p[0x84 / 4] != 1.0f || p[0x88 / 4] != 1.0f || pSelf[0x8c] == 0);
    pSelf[0x90] = bActive;
    u32 bit = 1u << *reinterpret_cast<s32*>(pSelf + 0x70);
    if (bit & 0x10080)
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourOnes_14130d930;
    }
    else if (bit & 0x1800408)
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourPosMax_14130d8e0;
    }
    else
    {
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourNegMax_14130d850;
        *reinterpret_cast<__m128*>(pSelf + 0xb0) = g_FourPosMax_14130d8e0;
    }
}

// @decomp va=0x140ad33c0 symbol=COP_RampScalarSplineSimple_Init status=cleaned name=C_OP_RampScalarSplineSimple::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RampScalarSplineSimple_Init(u8* pSelf)
{
    u32 bit = 1u << *reinterpret_cast<s32*>(pSelf + 0x70);
    if (bit & 0x10080)
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourOnes_14130d930;
    }
    else if (bit & 0x1800408)
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourZeros_14130d870;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourPosMax_14130d8e0;
    }
    else
    {
        *reinterpret_cast<__m128*>(pSelf + 0x90) = g_FourNegMax_14130d850;
        *reinterpret_cast<__m128*>(pSelf + 0xa0) = g_FourPosMax_14130d8e0;
    }
    f32 start = *reinterpret_cast<f32*>(pSelf + 0x78);
    if (start == *reinterpret_cast<f32*>(pSelf + 0x7c))
        *reinterpret_cast<f32*>(pSelf + 0x7c) = start + 0.001f;
}







