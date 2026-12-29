// @decomp-flags /fp:precise
// Particle emitter restart, emission gate, and read-mask helpers
#include "tier0/platform.h"

namespace {
struct Collection
{
    u8 pad[0x50];
    float time;
    u8 gap[12];
    float delta;
};

struct EmitterState
{
    float emitted, fraction;
    float start, baseTime;
    bool active;
};

struct ContinuousEmitter
{
    u8 pad[0x70];
    float start, rate, duration;
    u8 gap[0x10];
    bool disabled;
};

struct NoiseEmitter
{
    u8 pad[0x70];
    float start, duration;
};
}

// @decomp va=0x140ac9170 symbol=ContinuousEmitter_Restart_AC9170 status=cleaned name=C_OP_ContinuousEmitter::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void ContinuousEmitter_Restart_AC9170(ContinuousEmitter* op, Collection* particles, EmitterState* state)
{
    if (op->duration != 0.0f)
    {
        float start = op->start + particles->time;
        state->emitted = state->fraction = 0;
        state->start = start;
        state->baseTime = particles->time;
    }
}

// @decomp va=0x140ac9360 symbol=ContinuousEmitter_MayEmit_AC9360 status=cleaned name=C_OP_ContinuousEmitter::vfunc_38 subsys=particles
extern "C" DECOMP_NOINLINE bool ContinuousEmitter_MayEmit_AC9360(const ContinuousEmitter* op, const Collection* particles, const EmitterState* state)
{
    if (!state->active)
        return false;
    if (op->disabled)
        return false;
    if (op->rate <= 0.0f)
        return false;
    if (op->duration != 0.0f)
    {
        if (particles->time - particles->delta > op->start + state->baseTime + op->duration)
            return false;
    }
    return true;
}

// @decomp va=0x140ac9890 symbol=NoiseEmitter_MayEmit_AC9890 status=cleaned name=C_OP_NoiseEmitter::vfunc_38 subsys=particles
extern "C" DECOMP_NOINLINE bool NoiseEmitter_MayEmit_AC9890(const NoiseEmitter* op, const Collection* particles, const EmitterState* state)
{
    if (!state->active)
        return false;
    if (op->duration != 0.0f)
    {
        if (particles->time - particles->delta > op->start + state->baseTime + op->duration)
            return false;
    }
    return true;
}

// @decomp va=0x140ad4570 symbol=AxisSpin_ReadMask_AD4570 status=cleaned name=C_OP_AxisSpin::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE u32 AxisSpin_ReadMask_AD4570(const u8* op)
{
    u32 result = 0;
    if (op[0x70]) result |= 0x20;
    if (op[0x71])
        result |= 0x102;
    return result;
}

// @decomp va=0x140ad5460 symbol=ColorInterpolate_Init_AD5460 status=cleaned name=C_OP_ColorInterpolate::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void ColorInterpolate_Init_AD5460(u8* op)
{
    float* color = reinterpret_cast<float*>(op + 0x84);
    color[0] = op[0x70] / 255.0f;
    color[1] = op[0x71] / 255.0f;
    color[2] = op[0x72] / 255.0f;
}
