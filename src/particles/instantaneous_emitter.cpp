#include "tier0/platform.h"

namespace
{
struct InstantaneousEmitter
{
    byte state[0xa0];
    bool initialized;
};
extern "C" void ValidateEmitter_140AC8AC0(InstantaneousEmitter*);
}

// @decomp va=0x140ac8ab0 symbol=ResetInstantaneousEmitter_140AC8AB0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ResetInstantaneousEmitter_140AC8AB0(InstantaneousEmitter* emitter)
{
    emitter->initialized = false;
    ValidateEmitter_140AC8AC0(emitter);
}
