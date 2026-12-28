// Pure-leaf particle simulation operators (fade, clamp, oscillate, ramp, decay, vector ops).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>

extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourThrees_14130d8a0;
extern const __m128 g_FourFours_14130cd80;
extern const __m128 g_FourPointFives_14130d8b0;
extern const __m128 g_FourEps_14130d840;       // 1.1920929e-7f
extern const __m128 g_FourAbsMask_14130d8c0;   // 0x7fffffff
extern const __m128 g_FourSignBit_14130d780;   // 0x80000000
extern const __m128 g_FourMagic_14130d1d0;     // 8388608.0f
extern const __m128 g_FourEvenMask_14130d790;  // 0xfffffffe
}

struct CControlPointL2
{
    f32 m_flPos[3];      // +0x00
    f32 m_flPrevPos[3];  // +0x0c
    f32 m_flFwd[3];      // +0x18
    u8 _pad24[0x4c];
}; // size 0x70

struct CParticleCollL2
{
    u8 _pad00[0x30];
    __m128 m_fl4CurTime;          // +0x30
    u8 _pad40[0x0c];
    s32 m_nPaddedActiveParticles; // +0x4c
    f32 m_flCurTime;              // +0x50
    u8 _pad54[0x08];
    s32 m_nActiveParticles;       // +0x5c
    f32 m_flDt;                   // +0x60
    u8 _pad64[0xe8];
    s32 m_nHighestCP;             // +0x14c
    CControlPointL2* m_pCPs;      // +0x150
    u8 _pad158[0xd0];
    f32* m_pFloatAttrs[25];       // +0x228
    size_t m_nFloatStrides[25];   // +0x2f0
    f32* m_pInitFloatAttrs[25];   // +0x3b8
    size_t m_nInitFloatStrides[25]; // +0x480
    u8 _pad548[0x1e4];
    s32 m_nNumToDelete;           // +0x72c
    u32* m_pDeleteList;           // +0x730
};

static FORCEINLINE void KillParticleL2(CParticleCollL2* pParticles, s32 nParticle)
{
    pParticles->m_pDeleteList[pParticles->m_nNumToDelete] = static_cast<u32>(nParticle) & 0xffffffu;
    pParticles->m_nNumToDelete++;
}

static FORCEINLINE void KillParticlesMask4L2(CParticleCollL2* pParticles, s32 nBase, s32 nMask)
{
    if (nMask)
    {
        if (nMask & 1) KillParticleL2(pParticles, nBase + 0);
        if (nMask & 2) KillParticleL2(pParticles, nBase + 1);
        if (nMask & 4) KillParticleL2(pParticles, nBase + 2);
        if (nMask & 8) KillParticleL2(pParticles, nBase + 3);
    }
}

struct COP_FadeSimple
{
    u8 _pad00[0x70];
    f32 m_flFadeTime;    // +0x70
    f32 m_flInvFadeTime; // +0x74
};

struct COP_ClampScalar
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flMin;         // +0x74
    f32 m_flMax;         // +0x78
};

struct COP_ClampVector
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_vecMin[3];     // +0x74
    f32 m_vecMax[3];     // +0x80
};

struct COP_OscScalarSimple
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flRate;        // +0x74
    f32 m_flFrequency;   // +0x78
    f32 m_flOscRate;     // +0x7c
    f32 m_flPhase;       // +0x80
    u8 _pad84[0x0c];
    __m128 m_fl4Min;     // +0x90
    __m128 m_fl4Max;     // +0xa0
};

struct COP_RampLinearSimple
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flRate;        // +0x74
    f32 m_flStartTime;   // +0x78
    f32 m_flEndTime;     // +0x7c
    __m128 m_fl4Min;     // +0x80
    __m128 m_fl4Max;     // +0x90
};

struct COP_AlphaRadiusDecay
{
    u8 _pad00[0x70];
    f32 m_flMinValue;    // +0x70
};

struct COP_NormalizeVec
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    f32 m_flScale;       // +0x74
};

struct COP_RemapCPDirToVec
{
    u8 _pad00[0x70];
    s32 m_nField;        // +0x70
    s32 m_nCP;           // +0x74
    f32 m_flScale;       // +0x78
};


// @decomp va=0x140acf6a0 symbol=COP_FadeOutSimple_Operate status=cleaned name=C_OP_FadeOutSimple::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_FadeOutSimple_Operate(COP_FadeSimple* pOp, CParticleCollL2* pParticles)
{
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    size_t nInitAlphaStep = pParticles->m_nInitFloatStrides[7] / 4;
    size_t nAlphaStep = pParticles->m_nFloatStrides[7] / 4;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);
    __m128* pInitAlpha = reinterpret_cast<__m128*>(pParticles->m_pInitFloatAttrs[7]);
    __m128* pAlpha = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[7]);

    __m128 fl4Start = _mm_set1_ps(1.0f - pOp->m_flFadeTime);
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    s32 nBlocks = pParticles->m_nPaddedActiveParticles;
    __m128 fl4InvFade = _mm_set1_ps(pOp->m_flInvFadeTime);

    do
    {
        __m128 fl4IsZero = _mm_cmpeq_ps(_mm_setzero_ps(), *pLife);
        __m128 fl4Denom = _mm_or_ps(_mm_and_ps(fl4IsZero, g_FourEps_14130d840), *pLife);
        __m128 fl4Frac = _mm_mul_ps(_mm_rcp_ps(fl4Denom), _mm_sub_ps(fl4CurTime, *pCreate));
        __m128 fl4Mask = _mm_cmplt_ps(fl4Start, fl4Frac);
        if (_mm_movemask_ps(fl4Mask))
        {
            __m128 fl4One = g_FourOnes_14130d930;
            __m128 t = _mm_min_ps(fl4One, _mm_max_ps(g_FourZeros_14130d870, _mm_mul_ps(_mm_sub_ps(fl4Frac, fl4Start), fl4InvFade)));
            __m128 s = _mm_sub_ps(fl4One, _mm_mul_ps(_mm_sub_ps(g_FourThrees_14130d8a0, _mm_mul_ps(g_FourTwos_14130c860, t)), _mm_mul_ps(t, t)));
            __m128 val = _mm_min_ps(_mm_mul_ps(s, *pInitAlpha), *pAlpha);
            *pAlpha = _mm_or_ps(_mm_and_ps(val, fl4Mask), _mm_andnot_ps(fl4Mask, *pAlpha));
        }
        pCreate += nCreateStep;
        pLife += nLifeStep;
        pInitAlpha += nInitAlphaStep;
        pAlpha += nAlphaStep;
    } while (--nBlocks);
}

// @decomp va=0x140acf820 symbol=COP_ClampScalar_Operate status=cleaned name=C_OP_ClampScalar::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_ClampScalar_Operate(COP_ClampScalar* pOp, CParticleCollL2* pParticles, f32 flStrength)
{
    for (s32 i = 0; i < pParticles->m_nActiveParticles; ++i)
    {
        s32 nField = pOp->m_nField;
        f32* pVal = &pParticles->m_pFloatAttrs[nField][(i / 4) * pParticles->m_nFloatStrides[nField] + (i & 3)];
        f32 cur = *pVal;
        f32 clamped = (pOp->m_flMin > cur) ? pOp->m_flMin : ((pOp->m_flMax < cur) ? pOp->m_flMax : cur);
        *pVal = cur + (clamped - cur) * flStrength;
    }
}

// @decomp va=0x140acf8a0 symbol=COP_ClampVector_Operate status=cleaned name=C_OP_ClampVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_ClampVector_Operate(COP_ClampVector* pOp, CParticleCollL2* pParticles, f32 flStrength)
{
    for (s32 i = 0; i < pParticles->m_nActiveParticles; ++i)
    {
        s32 nField = pOp->m_nField;
        f32* pVec = &pParticles->m_pFloatAttrs[nField][(i / 4) * pParticles->m_nFloatStrides[nField] + (i & 3)];
        f32 x = pVec[0];
        f32 y = pVec[4];
        f32 z = pVec[8];
        f32 cx = (pOp->m_vecMin[0] > x) ? pOp->m_vecMin[0] : ((pOp->m_vecMax[0] < x) ? pOp->m_vecMax[0] : x);
        f32 cy = (pOp->m_vecMin[1] > y) ? pOp->m_vecMin[1] : ((pOp->m_vecMax[1] < y) ? pOp->m_vecMax[1] : y);
        f32 cz = (pOp->m_vecMin[2] > z) ? pOp->m_vecMin[2] : ((pOp->m_vecMax[2] < z) ? pOp->m_vecMax[2] : z);
        pVec[0] = x + (cx - x) * flStrength;
        pVec[4] = y + (cy - y) * flStrength;
        pVec[8] = z + (cz - z) * flStrength;
    }
}



// @decomp va=0x140ad3bc0 symbol=COP_Decay_Operate status=cleaned name=C_OP_Decay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_Decay_Operate(void* pOp, CParticleCollL2* pParticles)
{
    (void)pOp;
    s32 nCount = pParticles->m_nPaddedActiveParticles << 2;
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);

    for (s32 i = 0; i < nCount; i += 4)
    {
        __m128 fl4Life = *pLife;
        __m128 fl4Age = _mm_sub_ps(fl4CurTime, *pCreate);
        __m128 fl4Dead = _mm_or_ps(_mm_cmple_ps(fl4Life, fl4Age), _mm_cmple_ps(fl4Life, g_FourZeros_14130d870));
        KillParticlesMask4L2(pParticles, i, _mm_movemask_ps(fl4Dead));
        pCreate += nCreateStep;
        pLife += nLifeStep;
    }
}


// @decomp va=0x140ad4050 symbol=COP_RadiusDecay_Operate status=cleaned name=C_OP_RadiusDecay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_RadiusDecay_Operate(COP_AlphaRadiusDecay* pOp, CParticleCollL2* pParticles)
{
    __m128 fl4Min = _mm_set1_ps(pOp->m_flMinValue);
    s32 nCount = pParticles->m_nPaddedActiveParticles << 2;
    size_t nRadStep = pParticles->m_nFloatStrides[3] / 4;
    __m128* pRad = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[3]);

    for (s32 i = 0; i < nCount; i += 4)
    {
        KillParticlesMask4L2(pParticles, i, _mm_movemask_ps(_mm_cmple_ps(*pRad, fl4Min)));
        pRad += nRadStep;
    }
}


