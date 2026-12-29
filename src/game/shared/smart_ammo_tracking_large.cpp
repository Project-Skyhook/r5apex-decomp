// Source Engine: Checks whether a smart-ammo weapon is currently tracking a target.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

static FORCEINLINE byte* GetTarget(byte* entity)
{
    using Query = byte* (*)(byte*);
    return (*reinterpret_cast<Query**>(entity))[0x3B8 / 8](entity);
}

struct Weapon
{
    byte pad[0x1458];
    int count;
    unsigned targets[8];
    byte pad2[0x14DC - 0x147C];
    int locks[8];
};
}

// @decomp va=0x140a55980 symbol=SmartAmmo_IsTracking_140A55980 status=cleaned name=SmartAmmo_IsTracking subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmo_IsTracking_140A55980(Weapon* self, byte* target)
{
    if (GetTarget(target))
        target = GetTarget(target);
    for (int i = 0; i < self->count; ++i)
    {
        if (self->targets[i] == ~0u)
            continue;
        byte* other = Resolve(self->targets[i]);
        _ReadWriteBarrier();
        if (other)
        {
            if (GetTarget(other))
                other = GetTarget(other);
            if (other == target)
                return self->locks[i] != 0;
        }
    }
    return false;
}
