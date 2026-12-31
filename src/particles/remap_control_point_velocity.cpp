// @decomp-flags /d2SSAOptimizer-
#include "particles/control_point_position.h"
#include <intrin.h>

using ParticleStorage::ParticleCollection;

namespace
{
struct ControlPointVelocityToVector
{
    byte reserved[0x70];
    int output;
    int controlPoint;
    bool normalize;
    float scale;
};

extern "C" void __fastcall sub_140b17e10(ParticleCollection*, int, bool, Vector*);
}

// @decomp va=0x140ae1610 symbol=RemapCPVelocityToVector_140AE1610 status=cleaned name=C_OP_RemapCPVelocityToVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void RemapCPVelocityToVector_140AE1610(const ControlPointVelocityToVector* op, ParticleCollection* particles)
{
    Vector velocity;
    sub_140b17e10(particles, op->controlPoint, op->normalize, &velocity);
    const int index = op->output;
    const float scale = op->scale;
    const size_t blockStride = particles->strides[index] / 12;
    auto* output = reinterpret_cast<__m128*>(particles->attributes[index]);
    int blocks = particles->blocks;
    const float dx = velocity.x * scale;
    const float dy = velocity.y * scale;
    const float dz = velocity.z * scale;
    const __m128 x = _mm_set1_ps(dx);
    _ReadWriteBarrier();
    const __m128 y = _mm_set1_ps(dy);
    const __m128 z = _mm_set1_ps(dz);
    do
    {
        _mm_storeu_ps(reinterpret_cast<float*>(output + 0), x);
        _mm_storeu_ps(reinterpret_cast<float*>(output + 1), y);
        _mm_storeu_ps(reinterpret_cast<float*>(output + 2), z);
        output += blockStride * 3;
    } while (--blocks);
}
