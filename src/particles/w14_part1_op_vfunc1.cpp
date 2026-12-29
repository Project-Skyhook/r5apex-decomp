// C_OP_InterpolateRadius initialization routine.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C" const __m128 g_FourTwos_14130c860; // {2.0f, ...}

struct InterpRadiusOp
{
    u8 _pad00[0x70];
    f32 m_flStartTime;  // +0x70
    f32 m_flEndTime;    // +0x74
    u8 _pad78[0x0c];
    f32 m_flBias;       // +0x84
    u8 _pad88[0x08];
    __m128 m_vBiasInv;  // +0x90
    f32 m_flTimeInv;    // +0xa0
};

// Clamps bias (defaulting 0.0 to 0.5, range [0.01, 0.99]), computes reciprocal bias terms, and computes 1/(end-start).
// @decomp va=0x140ad5070 symbol=C_OP_InterpolateRadius_Init_140ad5070 status=cleaned name=C_OP_InterpolateRadius::Init subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_InterpolateRadius_Init_140ad5070(InterpRadiusOp* pOp)
{
    f32 flBias = pOp->m_flBias;
    if (flBias == 0.0f)
        flBias = 0.5f;
    pOp->m_flBias = flBias;
    if (flBias < 0.01f)
        flBias = 0.01f;
    else if (flBias > 0.99f)
        flBias = 0.99f;
    __m128 vb = _mm_set1_ps(flBias);
    __m128 r = _mm_rcp_ps(vb);
    __m128 r2 = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), vb));
    pOp->m_vBiasInv = _mm_sub_ps(r2, g_FourTwos_14130c860);
    f32 dt = pOp->m_flEndTime - pOp->m_flStartTime;
    pOp->m_flTimeInv = (dt == 0.0f) ? 8388608.0f : (1.0f / dt);
}
