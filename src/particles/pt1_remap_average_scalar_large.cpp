// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// Source Engine particles: C_OP_RemapAverageScalarValuetoCP::vfunc_14 (RemapAverageScalarToControlPoint) implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct RemapAverageScalar
{
    byte reserved[0x70];
    int input;
    float inputMin, inputMax;
    int controlPoint;
    float outputMin, outputMax;
};
struct ParticleCollection
{
    byte reserved00[0x5c];
    int count;
    byte reserved60[0x1c8];
    float* attributes[25];
    size_t strides[25];
};
struct Vec3
{
    float x, y, z;
};
extern "C" void SetParticleControlPoint_1405A8B20(ParticleCollection*, int, const Vec3*);

FORCEINLINE float ReadScalar(const ParticleCollection* collection, int attribute, int index)
{
    const size_t block = u32(index) >> 2;
    const size_t lane = index & 3;
    return collection->attributes[attribute][block * collection->strides[attribute] + lane];
}
}

// @decomp va=0x140ad26a0 symbol=RemapAverageScalarToControlPoint_140AD26A0 status=cleaned name=C_OP_RemapAverageScalarValuetoCP::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void RemapAverageScalarToControlPoint_140AD26A0(const RemapAverageScalar* op, ParticleCollection* collection)
{
    const int count = collection->count;
    int index = 0;
    float sum = 0.0f;
    for (; index < count; ++index)
        sum += ReadScalar(collection, op->input, index);

    const float value = sum / static_cast<float>(count);
    const float inputMin = op->inputMin;
    const float inputMax = op->inputMax;
    float result = op->outputMax;
    const float outputMin = op->outputMin;
    if (inputMin == inputMax)
    {
        if (!(value - inputMax >= 0.0f))
            result = outputMin;
    }
    else
    {
        const __m128 fraction = _mm_set_ss((value - inputMin) / (inputMax - inputMin));
        const __m128 clamped = _mm_min_ss(_mm_max_ss(fraction, _mm_setzero_ps()), _mm_set_ss(1.0f));
        const __m128 delta = _mm_set_ss(result - outputMin);
        result = _mm_cvtss_f32(_mm_mul_ss(delta, clamped)) + outputMin;
    }

    const Vec3 position{result, 0.0f, 0.0f};
    SetParticleControlPoint_1405A8B20(collection, op->controlPoint, &position);
}
