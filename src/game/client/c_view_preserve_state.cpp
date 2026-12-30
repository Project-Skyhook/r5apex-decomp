// @decomp-ltcg
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vec4Copy_t
{
    float v[4];
};

struct RenderStateCopy_t
{
    Vec4Copy_t b[25];      // +0x000..+0x18F (25 * 16 = 0x190)
    u32 f190, f194, f198, f19C;
    Vec4Copy_t b1A0;       // +0x1A0..+0x1AF
    u32 f1B0, f1B4, f1B8, f1BC;
    u8  c1C0;
    u8  c1C1;
    u8  m_pad1C2[6];
    u64 p1C8;
    u32 f1D0, f1D4, f1D8, f1DC;
    u32 f1E0, f1E4, f1E8, f1EC;
    u32 f1F0, f1F4, f1F8, f1FC;
};

static DECOMP_NOINLINE RenderStateCopy_t* RenderState_CopyAssign_14029F1E0(RenderStateCopy_t* dst, const RenderStateCopy_t* src)
{
    dst->b[0]  = src->b[0];  dst->b[1]  = src->b[1];  dst->b[2]  = src->b[2];  dst->b[3]  = src->b[3];
    dst->b[4]  = src->b[4];  dst->b[5]  = src->b[5];  dst->b[6]  = src->b[6];  dst->b[7]  = src->b[7];
    dst->b[8]  = src->b[8];  dst->b[9]  = src->b[9];  dst->b[10] = src->b[10]; dst->b[11] = src->b[11];
    dst->b[12] = src->b[12]; dst->b[13] = src->b[13]; dst->b[14] = src->b[14]; dst->b[15] = src->b[15];
    dst->b[16] = src->b[16]; dst->b[17] = src->b[17]; dst->b[18] = src->b[18]; dst->b[19] = src->b[19];
    dst->b[20] = src->b[20]; dst->b[21] = src->b[21]; dst->b[22] = src->b[22]; dst->b[23] = src->b[23];
    dst->b[24] = src->b[24];
    dst->f190 = src->f190; dst->f194 = src->f194; dst->f198 = src->f198; dst->f19C = src->f19C;
    dst->b1A0 = src->b1A0;
    dst->f1B0 = src->f1B0; dst->f1B4 = src->f1B4; dst->f1B8 = src->f1B8; dst->f1BC = src->f1BC;
    dst->c1C0 = src->c1C0;
    dst->c1C1 = src->c1C1;
    dst->p1C8 = src->p1C8;
    dst->f1D0 = src->f1D0; dst->f1D4 = src->f1D4; dst->f1D8 = src->f1D8; dst->f1DC = src->f1DC;
    dst->f1E0 = src->f1E0; dst->f1E4 = src->f1E4; dst->f1E8 = src->f1E8; dst->f1EC = src->f1EC;
    dst->f1F0 = src->f1F0; dst->f1F4 = src->f1F4; dst->f1F8 = src->f1F8; dst->f1FC = src->f1FC;
    return dst;
}

}

// @decomp va=0x14075ac40 symbol=CopyViewPreservingLocalState_14075AC40 status=matched name=sub_14075ac40 subsys=client_entities
extern "C" DECOMP_NOINLINE void CopyViewPreservingLocalState_14075AC40(RenderStateCopy_t* dst, const RenderStateCopy_t* src)
{
    const __m128 saved23 = _mm_loadu_ps(dst->b[23].v);
    const __m128 saved22 = _mm_loadu_ps(dst->b[22].v);
    const __m128 saved19 = _mm_loadu_ps(dst->b[19].v);
    const __m128 saved21 = _mm_loadu_ps(dst->b[21].v);
    const __m128 saved18 = _mm_loadu_ps(dst->b[18].v);
    const __m128 saved20 = _mm_loadu_ps(dst->b[20].v);
    const __m128 saved24 = _mm_loadu_ps(dst->b[24].v);
    const __m128 saved17 = _mm_loadu_ps(dst->b[17].v);
    const __m128 saved16 = _mm_loadu_ps(dst->b[16].v);
    RenderState_CopyAssign_14029F1E0(dst, src);
    _mm_storeu_ps(dst->b[24].v, saved24);
    _mm_storeu_ps(dst->b[16].v, saved16);
    _mm_storeu_ps(dst->b[17].v, saved17);
    _mm_storeu_ps(dst->b[18].v, saved18);
    _mm_storeu_ps(dst->b[19].v, saved19);
    _mm_storeu_ps(dst->b[20].v, saved20);
    _mm_storeu_ps(dst->b[21].v, saved21);
    _mm_storeu_ps(dst->b[22].v, saved22);
    _mm_storeu_ps(dst->b[23].v, saved23);
}
