// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zq2c_layer.cpp ---
namespace src_m0 {
namespace
{
struct Transition
{
    byte pad0[0x278];
    unsigned modes[16];
    float previousA, previousB;
    float timeA, timeB;
    float endA, endB;
    float valueA, valueB;
    float startA, startB;
    float stopA, stopB;
    float invalidateTime;
    byte pad1[4];
    float enterDuration, exitDuration;
    byte pad2[0x310-0x2f8];
    int mode;
    byte pad3[0x320-0x314];
    int cache;
    byte pad4[0x380-0x324];
    bool active;
};
struct Globals { byte pad[0x10]; float now; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    void StartTransition_140841E50(float,float*,float*,float*);
    void StopTransition_140841DA0(float,float*,float*,float*);
}
static DECOMP_NOINLINE float Evaluate_1407D4E20(float value,float start,float end)
{
    if (start == end)
        return value != 0.0f ? 1.0f : 0.0f;
    const __m128 ratio = _mm_div_ss(_mm_set_ss(g_Globals_14171F448->now-start),_mm_set_ss(end-start));
    const __m128 norm = _mm_min_ss(_mm_max_ss(ratio,_mm_setzero_ps()),_mm_set_ss(1.0f));
    if (0.0f > value)
        return _mm_cvtss_f32(_mm_sub_ss(_mm_mul_ss(norm,_mm_set_ss(value)),_mm_set_ss(value)));
    return _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(_mm_sub_ss(_mm_set_ss(1.0f),_mm_set_ss(value)),norm),_mm_set_ss(value)));
}
}

// @decomp va=0x140618670 symbol=SetLayerTransition_140618670 status=cleaned name=SetLayerTransition subsys=client_entities
extern "C" void SetLayerTransition_140618670(Transition* self,bool activate)
{
    const float now = g_Globals_14171F448->now;
    float first = now > self->endB ? Evaluate_1407D4E20(self->valueB,self->startB,self->stopB)
                                  : Evaluate_1407D4E20(self->previousB,self->timeB,self->endB);
    bool changing = first != 0.0f;
    if (!changing)
    {
        const float second = now > self->endA ? Evaluate_1407D4E20(self->valueA,self->startA,self->stopA)
                                             : Evaluate_1407D4E20(self->previousA,self->timeA,self->endA);
        changing = second != 0.0f;
    }
    const bool current = self->active;
    if (current == activate && changing && activate)
        return;
    if (!current && activate)
    {
        const auto mode = self->modes[self->mode];
        const auto second = mode >> 8;
        if (static_cast<byte>(mode))
        {
            StartTransition_140841E50(self->enterDuration,&self->valueA,&self->startA,&self->stopA);
            self->active = true;
        }
        if (static_cast<byte>(second))
        {
            StartTransition_140841E50(self->enterDuration,&self->valueB,&self->startB,&self->stopB);
            self->active = true;
        }
    }
    else
    {
        const auto mode = self->modes[self->mode];
        const auto second = mode >> 8;
        if (static_cast<byte>(mode))
        {
            StopTransition_140841DA0(self->exitDuration,&self->valueA,&self->startA,&self->stopA);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
        if (static_cast<byte>(second))
        {
            StopTransition_140841DA0(self->exitDuration,&self->valueB,&self->startB,&self->stopB);
            self->active = false;
            if (self->invalidateTime > 0.0f)
            {
                self->invalidateTime = 0.0f;
                self->cache = 0;
            }
        }
    }
}
} // namespace src_m0

// --- Merged from zq2c_rotation.cpp ---
namespace src_m1 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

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

// Callee stub for the matrix-to-angles conversion.
static DECOMP_NOINLINE void MatrixAngles_14042AAA0(const Matrix* matrix, Vector* angles)
{
    angles->x = matrix->rows[0][0];
}
}

extern "C" void AxisAngleMatrix_14042C990(const Vector*, float, Matrix*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Vector g_DefaultVector_167215060;

extern "C" __declspec(dllexport) void KeepAxisAngleHelpers(Vector* a, Matrix* m)
{
    AngleMatrix_14042CFC0(a, m);
    MatrixAngles_14042AAA0(m, a);
}

// @decomp va=0x1408b23e0 symbol=RotateAngles_1408B23E0 status=cleaned name=RotateAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* RotateAngles_1408B23E0(Vector* result, Vector* angles, Vector* axis, float degrees)
{
    float len = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
    if (!((float)fabs((double)(len - 1.f)) < 0.01f))
    {
        ScriptError_1408DDB70("rotationAxis is not normalized. Length of %.2f", _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(len))));
        *result = g_DefaultVector_167215060;
        return result;
    }

    alignas(16) Matrix transforms[2];
    auto& local = transforms[0];
    auto& rotation = transforms[1];
    Vector temp = {angles->x, angles->y, angles->z};
    AngleMatrix_14042CFC0(&temp, &local);
    AxisAngleMatrix_14042C990(axis, degrees, &rotation);

    // Compose the rotation with the input orientation.
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    __m128 j = _mm_load_ps(rotation.rows[1]);
    __m128 i = _mm_load_ps(rotation.rows[0]);
    __m128 b = _mm_load_ps(local.rows[1]);
    __m128 k = _mm_load_ps(rotation.rows[2]);
    __m128 a = _mm_load_ps(local.rows[0]);
    __m128 c = _mm_load_ps(local.rows[2]);

    __m128 x0 = _mm_mul_ps(a, _mm_shuffle_ps(i, i, 0));
    __m128 y0 = _mm_mul_ps(b, _mm_shuffle_ps(i, i, 0x55));
    __m128 z0 = _mm_mul_ps(c, _mm_shuffle_ps(i, i, 0xaa));
    __m128 w0 = _mm_and_ps(i, mask);
    __m128 x1 = _mm_mul_ps(a, _mm_shuffle_ps(j, j, 0));
    __m128 y1 = _mm_mul_ps(b, _mm_shuffle_ps(j, j, 0x55));
    __m128 z1 = _mm_mul_ps(c, _mm_shuffle_ps(j, j, 0xaa));
    __m128 w1 = _mm_and_ps(j, mask);

    __m128 row0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(z0, y0), x0), w0);
    __m128 row1 = _mm_add_ps(_mm_add_ps(_mm_add_ps(z1, y1), x1), w1);
    __m128 row2 = MultiplyRow(k, a, b, c, mask);
    _mm_store_ps(rotation.rows[0], row0);
    _mm_store_ps(rotation.rows[1], row1);
    _mm_store_ps(rotation.rows[2], row2);
    MatrixAngles_14042AAA0(&rotation, &temp);
    result->x = temp.x;
    result->y = temp.y;
    result->z = temp.z;
    return result;
}
} // namespace src_m1
