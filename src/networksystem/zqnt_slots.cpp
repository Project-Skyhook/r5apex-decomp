// Network: split-screen slot active query, iteration, and thread flag helpers.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    bool active;
    byte reserved[0x34a27];
};

struct SplitScreen
{
    void* methods;
    Slot slots[1];
};

struct ThreadState
{
    u16 slot;
    u16 flags;
};

extern "C" int g_nMaxSplitScreenPlayers;
extern "C" ThreadState* GetThreadState_1402C31F0(SplitScreen*, const char*, int);
}

// @decomp va=0x1402c3360 symbol=IsSlotActive_1402C3360 status=cleaned name=IsSlotActive subsys=network
extern "C" DECOMP_NOINLINE bool IsSlotActive_1402C3360(SplitScreen* self, int slot)
{
    if (slot < 0 || slot >= g_nMaxSplitScreenPlayers)
        return false;
    return self->slots[slot].active;
}

// @decomp va=0x1402c3380 symbol=NextActiveSlot_1402C3380 status=cleaned name=NextActiveSlot subsys=network
extern "C" DECOMP_NOINLINE int NextActiveSlot_1402C3380(SplitScreen* self, int slot)
{
    for (++slot; slot < g_nMaxSplitScreenPlayers; ++slot)
        if (self->slots[slot].active)
            return slot;
    return -1;
}

// @decomp va=0x1402c3420 symbol=SetThreadFlag_1402C3420 status=cleaned name=SetThreadFlag subsys=network
extern "C" DECOMP_NOINLINE bool SetThreadFlag_1402C3420(SplitScreen* self, const char* file, int line, bool value)
{
    ThreadState* state = GetThreadState_1402C31F0(self, file, line);
    bool old = (state->flags & 1) != 0;
    state->flags &= ~1;
    state->flags |= value;
    return old;
}
