#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"

namespace ClientLocalWeapon
{
extern "C" u32 g_LocalHandle_14172E9CC;
extern "C" void* GetWeapon_140A0EA90(u8*);

// @decomp va=0x140a0ee60 size=126 symbol=CheckLocalWeaponOwner_140A0EE60 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CheckLocalWeaponOwner_140A0EE60(u8* self)
{
    if (!GetWeapon_140A0EA90(self))
        return false;
    u32 local = g_LocalHandle_14172E9CC;
    if (local == ~0u)
        return false;
    auto& slot = g_entList_141f33f58[u16(local)];
    if (slot.serial != reinterpret_cast<volatile u16*>(&g_LocalHandle_14172E9CC)[1])
        return false;
    u8* player = slot.ent;
    if (!player)
        return false;
    const u32& handle = *reinterpret_cast<u32*>(self + 0xd44);
    if (!EntityHandles::IsAssigned(handle))
        return false;
    auto& owner = g_entList_141f33f58[u16(handle)];
    if (owner.serial != (handle >> 16) || !owner.ent)
        return false;
    return owner.ent == player;
}
}
