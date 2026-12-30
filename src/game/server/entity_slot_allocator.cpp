#include "tier0/platform.h"

namespace
{
struct SlotOwner
{
    byte pad[0x320];
    s64 slot;
};
extern "C" SlotOwner* g_Slots_14D4EBF50[128];
}

// @decomp va=0x140cbe4f0 symbol=AssignSlot_140CBE4F0 status=cleaned name=AssignSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AssignSlot_140CBE4F0(SlotOwner* owner)
{
    int slot = -1;
    for (int i = 0; i < 128; ++i)
    {
        if (!g_Slots_14D4EBF50[i])
            slot = i;
    }
    if (slot < 0)
        return false;
    g_Slots_14D4EBF50[slot] = owner;
    owner->slot = slot;
    return true;
}
