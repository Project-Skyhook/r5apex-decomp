// Source Engine particles: C_OP_StopAfterCPDuration::vfunc_14 (StopAfterCPDuration) implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct StopDurationOperator
{
    byte reserved[0x70];
    float duration;
    int controlPoint, component;
    bool destroyParticles, stopChildren;
};

struct ParticleControlPoints
{
    byte reserved[0x50];
    float time;
    byte reserved54[0x56];
    bool stopped;
    byte reservedAB[0xa1];
    int count;
    float (*points)[28];
};

extern "C" void StopParticleEmission_140B18DF0(ParticleControlPoints*, bool, bool, bool, bool);
}

// @decomp va=0x140add6a0 symbol=StopAfterCPDuration_140ADD6A0 status=cleaned name=C_OP_StopAfterCPDuration::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void StopAfterCPDuration_140ADD6A0(const StopDurationOperator* op, ParticleControlPoints* particles)
{
    if (particles->stopped)
        return;

    float duration = op->duration;
    int index = op->controlPoint;
    if (index > -1)
    {
        int last = particles->count - 1;
        index = index >= last ? last : index;
        index = index < 0 ? 0 : index;
        duration *= particles->points[index][op->component];
    }
    if (_mm_comigt_ss(_mm_set_ss(particles->time), _mm_set_ss(duration)))
        StopParticleEmission_140B18DF0(particles, false, op->destroyParticles, true, op->stopChildren);
}
