// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "mathlib/vmatrix.h"

#include <intrin.h>

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, matrix3x4_t* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->m_flMatVal[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->m_flMatVal[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->m_flMatVal[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

extern "C" void DrawAxes_140B78690(const Vector*, const Vector*, const Vector*, float,
    int, int, int, int, bool, float);

// @decomp va=0x140b785b0 symbol=DrawOrientedAxes_140B785B0 status=cleaned name=DrawOrientedAxes subsys=particles
extern "C" DECOMP_NOINLINE void DrawOrientedAxes_140B785B0(const Vector* origin, const Vector* angles,
    float radius, int red, int green, int blue, int alpha, bool, float duration)
{
    matrix3x4_t matrix;
    AngleMatrix_14042CFC0(angles, &matrix);
    Vector up, left;
    up.x = matrix.m_flMatVal[0][2];
    up.y = matrix.m_flMatVal[1][2];
    up.z = matrix.m_flMatVal[2][2];
    left.x = matrix.m_flMatVal[0][1];
    left.y = matrix.m_flMatVal[1][1];
    left.z = matrix.m_flMatVal[2][1];
    DrawAxes_140B78690(origin, &up, &left, radius, red, green, blue, alpha, true, duration);
}

#include "mathlib/atan2_turns.h"

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    return MathLib::Atan2Turns(input);
}

static DECOMP_NOINLINE float VecToYawDeg_140C40E80(const Vector* vector)
{
    if (vector->y == 0.0f && vector->x == 0.0f)
        return 0.0f;
    const __m128 pair = _mm_shuffle_ps(_mm_set_ss(vector->y), _mm_set_ss(vector->x), 0);
    const float* input = pair.m128_f32;
    float yaw = _mm_cvtss_f32(Atan2Turns_1402FE780(input)) * 6.2831854820251465f * 57.2957763671875f;
    if (yaw < 0.0f)
        yaw += 360.0f;
    return yaw;
}

namespace
{
struct IDebugOverlay
{
    struct Methods
    {
        void* reserved;
        void (*DrawOrientedBox)(IDebugOverlay*, const matrix3x4_t*, const Vector*, const Vector*, s32, s32, s32, s32, bool, float);
    }* methods;
};

struct CConVar
{
    u8 reserved[0x6c];
    s32 value;
};

extern "C" IDebugOverlay* g_pDebugOverlay_14D4ECC50;
extern "C" CConVar* g_pNoDepth_14234A6C8;
extern "C" float g_ZeroX_167215070;
extern "C" float g_ZeroZ_167215078;

}

// @decomp va=0x140b767c0 symbol=DrawOrientedBox_140B767C0 status=cleaned name=DrawOrientedBox subsys=particles
extern "C" DECOMP_NOINLINE void DrawOrientedBox_140B767C0(
    const Vector* origin, const Vector* mins, const Vector* maxs, const Vector* direction,
    s32 red, s32 green, s32 blue, s32, float duration)
{
    alignas(16) Vector angles;
    angles.x = g_ZeroX_167215070;
    angles.z = g_ZeroZ_167215078;
    matrix3x4_t transform;
    const float yaw = VecToYawDeg_140C40E80(direction);
    angles.y = yaw;
    AngleMatrix_14042CFC0(&angles, &transform);
    IDebugOverlay* overlay = g_pDebugOverlay_14D4ECC50;
    transform.m_flMatVal[0][3] = origin->x;
    transform.m_flMatVal[1][3] = origin->y;
    transform.m_flMatVal[2][3] = origin->z;
    if (overlay)
    {
        const bool noDepth = g_pNoDepth_14234A6C8->value == 0;
        overlay->methods->DrawOrientedBox(overlay, &transform, mins, maxs, red, green, blue, 20, noDepth, duration);
    }
}

// @decomp va=0x140b768a0 symbol=DrawOrientedBox_140B768A0 status=cleaned name=DrawOrientedBox subsys=particles
extern "C" DECOMP_NOINLINE void DrawOrientedBox_140B768A0(
    const Vector* origin, const Vector* mins, const Vector* maxs, const Vector* angles,
    s32 red, s32 green, s32 blue, s32 alpha, float duration)
{
    matrix3x4_t transform;
    AngleMatrix_14042CFC0(angles, &transform);
    IDebugOverlay* overlay = g_pDebugOverlay_14D4ECC50;
    transform.m_flMatVal[0][3] = origin->x;
    transform.m_flMatVal[1][3] = origin->y;
    transform.m_flMatVal[2][3] = origin->z;
    if (overlay)
    {
        const bool noDepth = g_pNoDepth_14234A6C8->value == 0;
        overlay->methods->DrawOrientedBox(overlay, &transform, mins, maxs, red, green, blue, alpha, noDepth, duration);
    }
}
