#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct BoundsVolumeRemap
{
    byte reserved[0x70];
    float inputMin, inputMax;
    int outputPoint;
    float outputMin, outputMax;
};

struct ParticleBounds
{
    byte reserved[0x1d0];
    float mins[3];
    float maxs[3];
};

extern "C" float ParticlePow_1411C57C0(float base, float exponent);
extern "C" void SetControlPoint_1405A8B20(ParticleBounds*, int, const float*);
}

// @decomp va=0x140ad25b0 symbol=RemapBoundingVolume_140AD25B0 status=cleaned name=C_OP_RemapBoundingVolumetoCP::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void RemapBoundingVolume_140AD25B0(const BoundsVolumeRemap* op, ParticleBounds* particlesInput)
{
    auto* particles = PointerOps::ThroughCarry(particlesInput);
    if (op->outputPoint < 0)
        return;

    float z = particles->maxs[2] - particles->mins[2];
    float x = particles->maxs[0] - particles->mins[0];
    float y = particles->maxs[1] - particles->mins[1];
    float side = ParticlePow_1411C57C0(y * x * z, 1.f / 3.f);
    auto RemapValue = [](float value, float a, float b, float c, float d)
    {
        if (a == b)
            return value - b >= 0.f ? d : c;

        float t = (value - a) / (b - a);
        __m128 clamped = _mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.f));
        return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(d - c), clamped)) + c;
    };
    float point[3] = {RemapValue(side, op->inputMin, op->inputMax, op->outputMin, op->outputMax), 0.f, 0.f};
    SetControlPoint_1405A8B20(particles, op->outputPoint, point);
}
