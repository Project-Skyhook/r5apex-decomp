#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Curve;
struct Sample
{
    const float* values;
    float weight[4];
    byte reserved[8];
};
extern "C" bool GetCurveSample_1402FC060(Curve*, int, float, Sample*);

FORCEINLINE __m128 Load2(const float* v)
{
    return _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(v)));
}

FORCEINLINE __m128 Load4(const float* v)
{
    return _mm_loadu_ps(v);
}
}

// @decomp va=0x1402fc380 symbol=SampleCurve4_1402FC380 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE __m128 SampleCurve4_1402FC380(Curve* curve, int index, float time)
{
    Sample sample;
    if (GetCurveSample_1402FC060(curve, index, time, &sample))
    {
        __m128 result = _mm_add_ps(_mm_mul_ps(Load4(sample.values), _mm_set1_ps(sample.weight[0])),
                         _mm_mul_ps(Load4(sample.values + 4), _mm_set1_ps(sample.weight[2])));
        result = _mm_add_ps(result, _mm_mul_ps(Load4(sample.values + 8), _mm_set1_ps(sample.weight[1])));
        return _mm_add_ps(result, _mm_mul_ps(Load4(sample.values + 12), _mm_set1_ps(sample.weight[3])));
    }
    else
    {
        return _mm_add_ps(_mm_mul_ps(Load4(sample.values), _mm_set1_ps(sample.weight[0])),
                         _mm_mul_ps(Load4(sample.values + 4), _mm_set1_ps(sample.weight[1])));
    }
}

// @decomp va=0x1402fc220 symbol=SampleCurve2_1402FC220 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE __m128 SampleCurve2_1402FC220(Curve* curve, int index, float time)
{
    Sample sample;
    if (GetCurveSample_1402FC060(curve, index, time, &sample))
    {
        __m128 v0 = Load2(sample.values);
        __m128 v1 = Load2(sample.values + 2);
        __m128 v2 = Load2(sample.values + 4);
        __m128 v3 = Load2(sample.values + 6);
        __m128 result = _mm_add_ps(_mm_mul_ps(v0, _mm_set1_ps(sample.weight[0])),
                         _mm_mul_ps(v1, _mm_set1_ps(sample.weight[2])));
        result = _mm_add_ps(result, _mm_mul_ps(v2, _mm_set1_ps(sample.weight[1])));
        return _mm_add_ps(result, _mm_mul_ps(v3, _mm_set1_ps(sample.weight[3])));
    }
    else
    {
        __m128 v0 = Load2(sample.values);
        __m128 v1 = Load2(sample.values + 2);
        return _mm_add_ps(_mm_mul_ps(v0, _mm_set1_ps(sample.weight[0])),
                         _mm_mul_ps(v1, _mm_set1_ps(sample.weight[1])));
    }
}
