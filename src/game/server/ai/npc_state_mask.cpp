#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct ConditionBits
{
    u32 low, middle, high;
};

struct NPCState
{
    byte pad[0x5A34];
    ConditionBits conditions;
};
}

// @decomp va=0x140ed9710 symbol=AI_GetStateMask_140ED9710 status=cleaned name=AI_GetStateMask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 AI_GetStateMask_140ED9710(const NPCState* selfInput)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    const NPCState* self = reinterpret_cast<const NPCState*>(selfBits);
    ConditionBits mask = {};
    mask.middle = 0xE000;
    const ConditionBits& state = self->conditions;
    const u32 active = (state.high & mask.high) | (state.middle & mask.middle) | (state.low & mask.low);
    return active ? 0x28u : 0u;
}
