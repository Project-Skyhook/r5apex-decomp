// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: C_OP_ContinuousEmitter::vfunc_1 (ValidateContinuousEmitter) implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ContinuousEmitter
{
    byte reserved[0x74];
    float emitRate, emissionDuration;
};
}

// @decomp va=0x140ac90d0 symbol=ValidateContinuousEmitter_140AC90D0 status=cleaned name=C_OP_ContinuousEmitter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void ValidateContinuousEmitter_140AC90D0(ContinuousEmitter* emitter)
{
    float rate = emitter->emitRate;
    if (0.f > rate)
    {
        emitter->emitRate = 0.f;
        rate = 0.f;
    }
    emitter->emitRate = rate;
    if (0.f > emitter->emissionDuration)
        emitter->emissionDuration = 0.f;
}
