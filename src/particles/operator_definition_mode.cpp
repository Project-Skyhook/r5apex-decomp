// @decomp-flags /d2SSAOptimizer-
// C_OP_ContinuousEmitter mode query helper
#include "tier0/platform.h"

namespace {
struct ContinuousEmitter
{
    u8 pad[0x70];
    float start, rate, duration;
    u8 gap[0x10];
    bool disabled;
};
}

// @decomp va=0x140ac93b0 symbol=ContinuousEmitter_Mode_AC93B0 status=cleaned name=C_OP_ContinuousEmitter::vfunc_21 subsys=particles
extern "C" DECOMP_NOINLINE int ContinuousEmitter_Mode_AC93B0(const ContinuousEmitter* op, u8 mode)
{
    if (!op->disabled)
        mode ^= 1;
    return mode;
}
