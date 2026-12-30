#include "tier0/platform.h"

struct Effect;
extern "C" void ProcessEffects_1407B3670(Effect**, u64, u64);

// @decomp va=0x1407a2090 symbol=ProcessEffectBatch_1407A2090 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ProcessEffectBatch_1407A2090(Effect** effects, u64 count)
{
    ProcessEffects_1407B3670(effects, 0, count);
}

// @decomp va=0x1407a20a0 symbol=ProcessEffectRange_1407A20A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ProcessEffectRange_1407A20A0(Effect** effects, u64 first, u64 count)
{
    ProcessEffects_1407B3670(effects, first, count);
}
