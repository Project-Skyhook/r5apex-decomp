// @decomp-flags /fp:precise
#include "game/server/entity_slot_handle.h"

namespace WeaponLock
{
struct Weapon
{
    byte pad[0x6ac4];
    ServerHandles::SlotHandle target;
    byte gap[0xc];
    float time;
};
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* g_Globals_14D4EC368;

// @decomp va=0x1410314b0 size=96 symbol=IsWeaponLockActive_1410314B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IsWeaponLockActive_1410314B0(Weapon* self)
{
    const auto& handle = self->target;
    if (!ServerHandles::IsAssigned(handle.index) || !handle.Resolve<false>())
        return false;
    if (g_Globals_14D4EC368->time > self->time + 5.0f)
    {
        self->target.index = ~0u;
        return false;
    }
    return true;
}
}
