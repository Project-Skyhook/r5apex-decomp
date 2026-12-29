// Source Engine: Validates whether a projectile can target an entity given team and settings.
#include "tier0/platform.h"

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

}

// @decomp va=0x1409e5990 symbol=Projectile_CheckTarget_1409E5990 status=cleaned name=Projectile_CheckTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Projectile_CheckTarget_1409E5990(byte* target, byte* owner, byte* settings, int mode)
{
    if (mode == 2)
        return false;

    using Team = unsigned (*)(byte*);
    using Check = bool (*)(byte*);
    unsigned team = (*reinterpret_cast<Team**>(target))[0x2C0 / 8](target);
    unsigned other = (*reinterpret_cast<Team**>(owner))[0x2C0 / 8](owner);
    if (!(*reinterpret_cast<volatile u64*>(owner + 0x9E8) & *reinterpret_cast<u64*>(target + 0x9E8)))
        return false;
    if (team <= 1)
    {
        if (!settings[0x248A])
            return false;
    }
    else if (other == team)
    {
        if (!settings[0x2488] && Resolve(*reinterpret_cast<unsigned*>(target + 0x43C)) != owner)
            return false;
    }
    else if (!settings[0x2489])
        return false;

    if ((*reinterpret_cast<Check**>(target))[0x6B8 / 8](target) && !settings[0x248B])
        return false;
    return true;
}
