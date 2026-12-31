#include "tier0/pointer_bits.h"
#include "game/server/entity_slot_handle.h"
#include "game/server/entity_handle_cast.h"

namespace
{
struct Weapon
{
    byte pad[0x11f0];
    ServerHandles::SlotHandle owner;
    byte pad11f4[0x2750 - 0x11f4];
    u32 state;
};

extern "C" s32 FindWeaponSlot_140B54680(u8*, u8*);
extern "C" s32 FindWeaponSlot_140B546E0(u8*, u8*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x14101e920 symbol=Weapon_GetInventorySlot_14101E920 status=cleaned name=Weapon_GetInventorySlot subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 Weapon_GetInventorySlot_14101E920(Weapon* weapon)
{
    auto* self = PointerOps::ThroughSimd(weapon);
    if (auto* owner = ServerHandles::ResolveEntity<u8>(self->owner.index))
    {
        if (PointerOps::ThroughCarry(self)->state - 1u > 4u)
            return FindWeaponSlot_140B54680(owner + 0x1688, reinterpret_cast<u8*>(self));
        return FindWeaponSlot_140B546E0(owner + 0x1688, reinterpret_cast<u8*>(self));
    }

    ScriptError_1408DDB70("Weapon doesn't have an owner.");
    return 0;
}
