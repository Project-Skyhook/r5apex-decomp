#include <intrin.h>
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

static FORCEINLINE u8* LookupEnt32(u32 h)
{
    if (h != 0xffffffffu)
    {
        u64 idx = static_cast<u16>(h);
        if (g_ClientEntList_141F33F58[idx].serial == (h >> 16))
        {
            return g_ClientEntList_141F33F58[idx].entity;
        }
    }
    return nullptr;
}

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

// @decomp va=0x140a5a8d0 size=117 status=cleaned symbol=ClientWeapon_GetAmmoInSource_140A5A8D0
extern "C" DECOMP_NOINLINE u32 ClientWeapon_GetAmmoInSource_140A5A8D0(u8* self, s32 src)
{
    u32 ammo;
    if (src == 0)
    {
        ammo = *reinterpret_cast<u32*>(self + 0x1338);
    }
    else
    {
        u8* owner = LookupEnt32(*reinterpret_cast<u32*>(self + 0x1300));
        u8* info = *reinterpret_cast<u8**>(self + 0x16b8);
        s32 ammoType = *reinterpret_cast<s32*>(info + 0x268);
        ammo = *reinterpret_cast<u32*>(owner + 0x1ec8 + static_cast<s64>(ammoType) * 4);
    }
    s32 perShotInput = *reinterpret_cast<s32*>(self + 0x1b58);
    unsigned perShotBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(perShotInput)));
    s32 perShot = static_cast<s32>(perShotBits);
    if (perShot <= 0)
    {
        perShot = 0;
    }
    if (self[0x1b86] != 0 && perShot != 0)
    {
        return (ammo - 1u + static_cast<u32>(perShot)) / static_cast<u32>(perShot);
    }
    return ammo;
}
