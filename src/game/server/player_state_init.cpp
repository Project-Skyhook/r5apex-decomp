#include "tier0/platform.h"

namespace
{
struct PlayerState
{
    void* vtable;
};
extern "C" byte g_PlayerStateTable_141541490[];
}

// @decomp va=0x140db7d60 symbol=InitPlayerState_140DB7D60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE PlayerState* InitPlayerState_140DB7D60(PlayerState* state)
{
    state->vtable = g_PlayerStateTable_141541490;
    return state;
}
