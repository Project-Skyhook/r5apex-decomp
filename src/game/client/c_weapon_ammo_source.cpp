#include "game/shared/weapon_ammo_source.h"

namespace
{
struct ClientSlot
{
    u8* entity;
    u32 serial;
    u8 reserved[20];
};
extern "C" ClientSlot g_ClientEntList_141F33F58[];

static FORCEINLINE bool ClientHasPlayerOwner(u8* weapon)
{
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    if (handle == ~0u)
        return false;
    const auto& slot = g_ClientEntList_141F33F58[u16(handle)];
    if (slot.serial != handle >> 16 || !slot.entity)
        return false;
    auto** methods = *reinterpret_cast<void***>(slot.entity);
    return reinterpret_cast<void* (*)(u8*)>(methods[0x550 / 8])(slot.entity) != nullptr;
}
}

// @decomp va=0x140a5a950 size=130 symbol=ClientWeapon_ValidateAmmoSource_140A5A950 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_ValidateAmmoSource_140A5A950(u8* weapon, u32 source, const char* name)
{
    return WeaponAmmo::ValidateAmmoSource<ClientHasPlayerOwner>(weapon, source, name);
}
