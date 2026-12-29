// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ParticleCollection
{
    byte reserved[0x50];
    float time;
    byte reserved54[8];
    int count;
    byte reserved60[0x4e];
    bool endCap;
    byte reservedAF[0x179];
    float* attributes[25];
    size_t strides[25];
};

struct LerpEndCapVector
{
    struct Methods
    {
        void* reserved[2];
        size_t (*FixedContextBytes)(const LerpEndCapVector*);
        size_t (*PerParticleContextBytes)(const LerpEndCapVector*);
    }* methods;
    byte reserved08[0x68];
    float duration;
    int field;
    float x, y, z;
};

struct Vec3 { float x, y, z; };

FORCEINLINE float* Attribute(const ParticleCollection* particles, int field, int i)
{
    const size_t offset = (i / 4) * particles->strides[field] + (i & 3);
    return particles->attributes[field] + offset;
}
}

// @decomp va=0x140ad1c80 symbol=LerpEndCapVector_140AD1C80 status=matched name=C_OP_LerpEndCapVector::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void LerpEndCapVector_140AD1C80(const LerpEndCapVector* op, ParticleCollection* particles,
    float strength, float* context)
{
    if (!particles->endCap)
        return;

    const size_t base = reinterpret_cast<size_t>(context);
    auto* initial = reinterpret_cast<Vec3*>((base + 15 + op->methods->FixedContextBytes(op)) & ~size_t(15));
    op->methods->PerParticleContextBytes(op);

    if (*context < 0.0f)
    {
        *context = particles->time;
        Vec3* snapshot = initial;
        for (int i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)); i < particles->count; ++i)
        {
            const float* value = Attribute(particles, op->field, i);
            Vec3 point = {value[0], value[4], value[8]};
            snapshot->x = point.x;
            snapshot->y = point.y;
            snapshot->z = point.z;
            ++snapshot;
        }
    }

    if (particles->count <= 0)
        return;
    const float* snapshot = &initial->z;
    for (int i = 0; i < particles->count; ++i, snapshot += 3)
    {
        const float elapsed = (particles->time - *context) / (op->duration + 1.1920928955078125e-7f);
        if (elapsed > 1.0f)
            continue;

        const float dx = op->x - snapshot[-2];
        const float dy = op->y - snapshot[-1];
        const float dz = op->z - snapshot[0];
        const float fraction = elapsed * strength;
        const float x = dx * fraction + snapshot[-2];
        const float y = dy * fraction + snapshot[-1];
        const float z = dz * fraction + snapshot[0];
        float* value = Attribute(particles, op->field, i);
        value[8] = z;
        value[0] = x;
        value[4] = y;
    }
}

