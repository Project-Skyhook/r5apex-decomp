#include "local_player_lookup.h"

namespace
{
struct Player
{
    byte reserved[0x16f4];
    u32 weapon;
};

static FORCEINLINE u8* ResolveWeapon(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

extern "C" int Weapon_CheckPlayer_A5A6A0(u8*);
extern "C" u32 ClientWeapon_GetAmmoInSource_140A5A8D0(u8*, int);
extern "C" void SetValue_1406E7A50(void*, float);
}

// @decomp va=0x14073d860 symbol=UpdateClipCount_14073D860 status=cleaned name=UpdateClipCount subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClipCount_14073D860(void* self)
{
    const auto* player = reinterpret_cast<Player*>(ClientHandles::ResolveLocalByIndex(ClientHandles::g_LocalPlayer_14172E9CC));
    if (!player)
        return;

    auto* weapon = ResolveWeapon(player->weapon);
    u32 count;
    if (weapon)
        count = ClientWeapon_GetAmmoInSource_140A5A8D0(weapon, Weapon_CheckPlayer_A5A6A0(weapon));
    else
        count = 0;
    SetValue_1406E7A50(self, static_cast<float>(count));
}
