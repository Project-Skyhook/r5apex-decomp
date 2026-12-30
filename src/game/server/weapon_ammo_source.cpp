#include "game/shared/weapon_ammo_source.h"
#include "game/server/entity_handle_lookup.h"

namespace
{

static FORCEINLINE bool ServerHasPlayerOwner(u8* weapon)
{
    using namespace ServerHandles;
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x11f0);

    if (!IsAssigned(handle))
        return false;
    if (g_EntInfoList_14241F1A8[u16(handle)].serial != handle >> 16)
        return false;
    u8* owner = g_EntInfoList_14241F1A8[u16(handle)].entity;
    if (!owner)
        return false;
    auto** methods = *reinterpret_cast<void***>(owner);
    return reinterpret_cast<bool (*)(u8*)>(methods[0x2e8 / 8])(owner);
}
}

// @decomp va=0x14101dd90 size=134 symbol=ServerWeapon_ValidateAmmoSource_14101DD90 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWeapon_ValidateAmmoSource_14101DD90(u8* weapon, u32 source, const char* name)
{
    return WeaponAmmo::ValidateAmmoSource<ServerHasPlayerOwner>(weapon, source, name);
}
