#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte prefix[0x1448];
    bool targeting;
};
struct Inventory
{
    byte prefix[0x2c];
    u32 weapons[6];
    u32 active[3];
};
struct Player
{
    byte prefix[0x16b0];
    Inventory inventory;
};
struct Entry
{
    Weapon* weapon;
    u32 serial;
    byte reserved[0x14];
};
extern "C" Entry g_ClientEntList_141F33F58[];

static FORCEINLINE Weapon* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_ClientEntList_141F33F58[handle & 65535u];
    if (entry.serial != (handle >> 16)) return nullptr;
    return entry.weapon;
}
}

// @decomp va=0x140966b70 symbol=GetTargetingWeapon_140966B70 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Weapon* GetTargetingWeapon_140966B70(Player* player)
{
    const auto& inventory = player->inventory;
    for (u64 i = 0; i < 3; ++i)
    {
        auto* weapon = Resolve(inventory.active[u32(i)]);
        if (weapon && weapon->targeting)
            return weapon;
    }
    for (s64 j = 0; j < 6; ++j)
    {
        if (u32(j) >= 6) continue;
        auto* weapon = Resolve(inventory.weapons[int(j)]);
        if (weapon && weapon->targeting)
            return weapon;
    }
    return nullptr;
}
