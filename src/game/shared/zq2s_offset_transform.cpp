// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float rows[3][4];
};

struct TransformOffsets
{
    Vector position;
    Vector angles;
    byte reserved[0x7c - 2 * sizeof(Vector)];
    Vector positionOffset;
    Vector angleOffset;
};

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

extern "C" __declspec(align(16)) const float g_TranslationMask_14130D920[4];

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}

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

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, Matrix* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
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
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->rows[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->rows[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->rows[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

static DECOMP_NOINLINE void MatrixInverse_14042B470(const Matrix* in, Matrix* out)
{
    out->rows[0][0] = in->rows[0][0];
    out->rows[0][1] = in->rows[1][0];
    out->rows[0][2] = in->rows[2][0];
    out->rows[1][0] = in->rows[0][1];
    out->rows[1][1] = in->rows[1][1];
    out->rows[1][2] = in->rows[2][1];
    out->rows[2][0] = in->rows[0][2];
    out->rows[2][1] = in->rows[1][2];
    out->rows[2][2] = in->rows[2][2];
    out->rows[0][3] = -(out->rows[0][0] * in->rows[0][3] + out->rows[0][1] * in->rows[1][3] + out->rows[0][2] * in->rows[2][3]);
    out->rows[1][3] = -(out->rows[1][0] * in->rows[0][3] + out->rows[1][1] * in->rows[1][3] + out->rows[1][2] * in->rows[2][3]);
    out->rows[2][3] = -(out->rows[2][0] * in->rows[0][3] + out->rows[2][1] * in->rows[1][3] + out->rows[2][2] * in->rows[2][3]);
}

static DECOMP_NOINLINE void ConcatTransforms_14042C060(const Matrix* left, const Matrix* right, Matrix* result)
{
    __m128 mask = _mm_load_ps(g_TranslationMask_14130D920);
    __m128 j = LoadRow(left->rows[1]);
    __m128 i = LoadRow(left->rows[0]);
    __m128 k = LoadRow(left->rows[2]);
    __m128 b = LoadRow(right->rows[1]);
    __m128 c = LoadRow(right->rows[2]);
    __m128 a = LoadRow(right->rows[0]);
    _mm_storeu_ps(result->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(result->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(result->rows[2], MultiplyRow(k, a, b, c, mask));
}
}

extern "C" __declspec(dllexport) void KeepOffsetHelpers(Vector* a, Matrix* m, Matrix* out)
{
    AngleMatrix_14042CFC0(a, m);
    MatrixInverse_14042B470(m, out);
    ConcatTransforms_14042C060(m, out, out);
}

// @decomp va=0x140a08e20 symbol=ComposeOffsetTransform_140A08E20 status=cleaned name=ComposeOffsetTransform subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ComposeOffsetTransform_140A08E20(
    const TransformOffsets* offsets, const Vector* origin, const Vector* angles, Matrix* result)
{
    struct Matrices { Matrix input, rotation, inverse; } matrices;
    AngleMatrix_14042CFC0(angles, &matrices.input);
    matrices.input.rows[0][3] = origin->x;
    matrices.input.rows[1][3] = origin->y;
    matrices.input.rows[2][3] = origin->z;
    MatrixInverse_14042B470(&matrices.input, &matrices.inverse);

    const Vector combinedAngles = {
        offsets->angleOffset.x + offsets->angles.x,
        offsets->angleOffset.y + offsets->angles.y,
        offsets->angleOffset.z + offsets->angles.z
    };
    AngleMatrix_14042CFC0(&combinedAngles, &matrices.rotation);
    __m128 mask = _mm_load_ps(g_TranslationMask_14130D920);
    __m128 j = LoadRow(matrices.rotation.rows[1]);
    __m128 i = LoadRow(matrices.rotation.rows[0]);
    __m128 k = LoadRow(matrices.rotation.rows[2]);
    __m128 b = LoadRow(matrices.inverse.rows[1]);
    __m128 c = LoadRow(matrices.inverse.rows[2]);
    __m128 a = LoadRow(matrices.inverse.rows[0]);
    _mm_storeu_ps(result->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(result->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(result->rows[2], MultiplyRow(k, a, b, c, mask));
    ConcatTransforms_14042C060(&matrices.input, result, result);
    float x = (offsets->positionOffset.x + offsets->position.x) + result->rows[0][3];
    float z = (offsets->positionOffset.z + offsets->position.z) + result->rows[2][3];
    float y = (offsets->positionOffset.y + offsets->position.y) + result->rows[1][3];
    result->rows[2][3] = z;
    result->rows[0][3] = x;
    result->rows[1][3] = y;
}
