// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: C_OP_FadeInSimple::vfunc_14 (COP_FadeInSimple_Operate) implementation.

#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C" {
extern const __m128 g_FourZeros_14130d870;
extern const __m128 g_FourOnes_14130d930;
extern const __m128 g_FourTwos_14130c860;
extern const __m128 g_FourThrees_14130d8a0;
extern const __m128 g_FourEps_14130d840;       // 1.1920929e-7f
}

namespace
{
struct CParticleCollL2
{
    byte reserved[0x30];
    __m128 m_fl4CurTime;
    byte reserved40[0xc];
    s32 m_nPaddedActiveParticles;
    byte reserved50[0x1d8];
    f32* m_pFloatAttrs[25];
    size_t m_nFloatStrides[25];
    f32* m_pInitFloatAttrs[25];
    size_t m_nInitFloatStrides[25];
};

struct COP_FadeSimple
{
    u8 _pad00[0x70];
    f32 m_flFadeTime;    // +0x70
    f32 m_flInvFadeTime; // +0x74
};

}

// @decomp va=0x140acf520 symbol=COP_FadeInSimple_Operate status=cleaned name=C_OP_FadeInSimple::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void COP_FadeInSimple_Operate(COP_FadeSimple* pOp, CParticleCollL2* pParticles)
{
    size_t nCreateStep = pParticles->m_nFloatStrides[8] / 4;
    size_t nLifeStep = pParticles->m_nFloatStrides[1] / 4;
    size_t nInitAlphaStep = pParticles->m_nInitFloatStrides[7] / 4;
    size_t nAlphaStep = pParticles->m_nFloatStrides[7] / 4;
    __m128* pCreate = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[8]);
    __m128* pLife = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[1]);
    __m128* pInitAlpha = reinterpret_cast<__m128*>(pParticles->m_pInitFloatAttrs[7]);
    __m128* pAlpha = reinterpret_cast<__m128*>(pParticles->m_pFloatAttrs[7]);

    __m128 one = g_FourOnes_14130d930;
    __m128 zero = g_FourZeros_14130d870;
    __m128 fl4Start = _mm_set1_ps(pOp->m_flFadeTime);
    __m128 fl4CurTime = pParticles->m_fl4CurTime;
    s32 nBlocks = pParticles->m_nPaddedActiveParticles;
    __m128 fl4InvFade = _mm_set1_ps(pOp->m_flInvFadeTime);
    const __m128 exactZero = _mm_setzero_ps();
    do
    {
        __m128 fl4IsZero = _mm_cmpeq_ps(*pLife, exactZero);
        __m128 fl4Denom = _mm_or_ps(_mm_and_ps(fl4IsZero, g_FourEps_14130d840), *pLife);
        __m128 fl4Frac = _mm_mul_ps(_mm_rcp_ps(fl4Denom), _mm_sub_ps(fl4CurTime, *pCreate));
        fl4Frac = _mm_max_ps(zero, _mm_min_ps(one, fl4Frac));
        __m128 fl4Mask = _mm_cmplt_ps(fl4Frac, fl4Start);
        if (_mm_movemask_ps(fl4Mask))
        {
            __m128 t = _mm_min_ps(one, _mm_max_ps(exactZero, _mm_mul_ps(_mm_sub_ps(fl4Frac, zero), fl4InvFade)));
            __m128 s = _mm_mul_ps(_mm_sub_ps(g_FourThrees_14130d8a0, _mm_mul_ps(t, g_FourTwos_14130c860)), _mm_mul_ps(t, t));
            __m128 val = _mm_add_ps(_mm_mul_ps(s, *pInitAlpha), zero);
            *pAlpha = _mm_or_ps(_mm_and_ps(val, fl4Mask), _mm_andnot_ps(fl4Mask, *pAlpha));
            one = g_FourOnes_14130d930;
            zero = g_FourZeros_14130d870;
        }
        pCreate += nCreateStep;
        pLife += nLifeStep;
        pInitAlpha += nInitAlphaStep;
        pAlpha += nAlphaStep;
    } while (--nBlocks);
}
