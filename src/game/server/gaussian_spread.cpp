// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <emmintrin.h>

namespace
{
struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};

extern "C" RandomStream g_Random_14241D000;
extern "C" const __m128 g_FastLogMask_1672151B0;
extern "C" float g_Epsilon_163FEA524;
extern "C" void VectorVectors_14042BA20(const Vector*, Vector*, Vector*);
extern "C" float Tan_1412042B0(float);

FORCEINLINE float Sample()
{
    auto* random = &g_Random_14241D000;
    return random->methods->RandomFloat(random, -1.0f, 1.0f);
}

FORCEINLINE float GaussianScale(float squaredRadius)
{
    const __m128 value = _mm_set1_ps(squaredRadius);
    const __m128 one = _mm_set1_ps(1.0f);
    const __m128 mantissa = _mm_or_ps(_mm_castsi128_ps(_mm_and_si128(_mm_set1_epi32(0x007fffff), _mm_castps_si128(value))), one);

    __m128 polynomial = _mm_mul_ps(_mm_set1_ps(-0.03443600609898567f), mantissa);
    polynomial = _mm_add_ps(polynomial, _mm_set1_ps(0.3182133734226227f));
    polynomial = _mm_add_ps(_mm_mul_ps(polynomial, mantissa), _mm_set1_ps(-1.2315303087234497f));
    polynomial = _mm_add_ps(_mm_mul_ps(polynomial, mantissa), _mm_set1_ps(2.5988452434539795f));
    polynomial = _mm_add_ps(_mm_mul_ps(polynomial, mantissa), _mm_set1_ps(-3.3241989612579346f));
    polynomial = _mm_add_ps(_mm_mul_ps(polynomial, mantissa), _mm_set1_ps(3.1157898902893066f));
    polynomial = _mm_mul_ps(polynomial, _mm_sub_ps(mantissa, one));

    const __m128i exponent = _mm_srli_epi32(_mm_and_si128(_mm_set1_epi32(0x7f800000), _mm_castps_si128(value)), 23);
    const __m128 logarithm = _mm_add_ps(polynomial, _mm_cvtepi32_ps(_mm_sub_epi32(exponent, _mm_set1_epi32(127))));
    const float logRadius = _mm_cvtss_f32(_mm_and_ps(logarithm, g_FastLogMask_1672151B0)) * 0.6931471824645996f;
    const float variance = logRadius * -2.0f / squaredRadius;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(variance)));
}
}

// @decomp va=0x140c42a60 size=622 symbol=GetGaussianSpreadDirection_140C42A60 status=cleaned name=GetGaussianSpreadDirection subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* GetGaussianSpreadDirection_140C42A60(Vector* result, const Vector* forward, float angle)
{
    Vector right, up;
    VectorVectors_14042BA20(forward, &right, &up);
    float x;
    float y;
    float squaredRadius;
    do
    {
        x = Sample();
        y = Sample();
        squaredRadius = y * y + x * x;
    } while (squaredRadius == 0.0f || squaredRadius > 1.0f);

    const float radialScale = GaussianScale(squaredRadius);
    const float tangent = Tan_1412042B0(angle * 0.5f * 0.01745329238474369f) * 0.5f;
    const float yScale = (radialScale * y) * tangent;
    const float xScale = (radialScale * x) * tangent;
    const Vector projected{
        (right.x * xScale + forward->x) + up.x * yScale,
        (right.y * xScale + forward->y) + up.y * yScale,
        (right.z * xScale + forward->z) + up.z * yScale
    };
    float rx = projected.x;
    float ry = projected.y;
    float rz = projected.z;
    const auto xSquared = rx * rx;
    const auto ySquared = ry * ry;
    const auto zSquared = rz * rz;
    const float squared = ySquared + xSquared + zSquared;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    const __m128 denominator = _mm_max_ss(_mm_set_ss(length), _mm_set_ss(g_Epsilon_163FEA524));
    const float inverse = 1.0f / _mm_cvtss_f32(denominator);
    const float nx = rx * inverse;
    const float ny = ry * inverse;
    const float nz = rz * inverse;
    result->x = nx;
    result->y = ny;
    result->z = nz;
    return result;
}
