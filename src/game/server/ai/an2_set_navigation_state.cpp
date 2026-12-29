// Server AI set NPC navigation state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NetworkFlags
{
    byte pad[0x40];
    volatile short flags[1];
};
struct NetworkState
{
    byte pad[0x78];
    NetworkFlags* entities;
};
struct NPC
{
    byte base[0x58];
    short entityIndex;
    byte netState[0x5b4 - 0x5a];
    unsigned flags;
    byte pad[0x5a88 - 0x5b8];
    int navigationState;
};
}
extern "C" NetworkState* g_AI_NetworkState;

static FORCEINLINE void SetFlags(NPC* self, unsigned before, unsigned after)
{
    if (before != after)
    {
        if (self->entityIndex != -1)
            _InterlockedOr16(&g_AI_NetworkState->entities->flags[self->entityIndex], 0x200);
        self->flags = after;
    }
}

// @decomp va=0x140ec1230 symbol=SetNPCNavigationState status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNPCNavigationState(NPC* self, bool moving)
{
    const unsigned flags = self->flags;
    if (moving)
    {
        SetFlags(self, flags, flags | 0x10);
        self->navigationState = 2;
    }
    else
    {
        SetFlags(self, flags, flags & ~0x10u);
        self->navigationState = 1;
    }
}
