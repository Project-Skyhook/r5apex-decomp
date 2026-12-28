// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerEffectState
{
struct Instance
{
    u8 reserved[0x58];
    u16 index;
    u8 reserved2[0xad2];
    u32 sequence;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;
extern "C" Instance* g_state_14D4ECEF8;
}

using namespace ServerEffectState;

// @decomp va=0x140c33400 symbol=Server_AdvanceEffectSequence status=cleaned name=sub_140c33400 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Server_AdvanceEffectSequence()
{
    auto* state = g_state_14D4ECEF8;
    u32 previous = state->sequence;
    u32 next = (previous + 1) & 0x3ff;
    if (previous != next)
    {
        int index = state->index;
        if ((short)index != -1)
            _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        state->sequence = next;
    }
    return previous;
}
