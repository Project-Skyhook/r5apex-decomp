#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte reserved[0x29d8];
    u16 definition;
};

struct Inventory;

struct Player
{
    byte reserved[0x16b0];
    byte inventory[0x54];
    unsigned latestPrimaryWeapon;
};

struct WeaponDefinition
{
    byte reserved[0x264];
    int category;
};

struct WeaponTableEntry
{
    byte reserved[16];
    WeaponDefinition* data;
};

struct Slot
{
    Weapon* weapon;
    unsigned serial;
    byte reserved[20];
};

extern "C" Slot g_Entities_141F33F58[];
extern "C" WeaponTableEntry* g_Weapons_142327DE8;
extern "C" int Player_GetWeaponSlot_1407D0800(Player*, Weapon*);
extern "C" bool HasWeapon_1407CE580(Inventory*, Weapon*);
extern "C" Weapon* Player_FindNextWeapon_1407D08D0(Player*, Weapon*, bool, int);
extern "C" Weapon* ClientState_Category2_1407D09F0(Player*);
extern "C" bool HasWeaponAmmo_140A5ABB0(Weapon*);

FORCEINLINE Weapon* ResolveWeapon(unsigned handle)
{
    if (handle != ~0u)
    {
        const Slot& slot = g_Entities_141F33F58[static_cast<u16>(handle)];
        if (slot.serial == (handle >> 16))
            return slot.weapon;
    }
    return nullptr;
}

FORCEINLINE bool AllowCategoryFallback(const Weapon* weapon)
{
    if (!weapon)
        return true;
    const unsigned definition = weapon->definition;
    const auto* table = g_Weapons_142327DE8;
    const auto* data = table[definition].data;
    return data->category != 2;
}
}

// @decomp va=0x140867a60 symbol=SelectReplacementWeapon_140867A60 status=cleaned name=SelectReplacementWeapon subsys=client_entities
extern "C" DECOMP_NOINLINE Weapon* SelectReplacementWeapon_140867A60(Player* player, Weapon* current, bool allowEmpty)
{
    if (Player_GetWeaponSlot_1407D0800(player, current) == 4)
    {
        Weapon* previous = ResolveWeapon(player->latestPrimaryWeapon);
        if (HasWeapon_1407CE580(reinterpret_cast<Inventory*>(player->inventory), previous) && previous)
            return previous;
    }

    Weapon* replacement = Player_FindNextWeapon_1407D08D0(player, current, true, -1);
    if (!replacement && AllowCategoryFallback(current))
    {
        Weapon* fallback = ClientState_Category2_1407D09F0(player);
        if (fallback && HasWeaponAmmo_140A5ABB0(fallback))
            return fallback;
        replacement = nullptr;
    }
    if (replacement || !allowEmpty)
        return replacement;

    replacement = Player_FindNextWeapon_1407D08D0(player, current, false, -1);
    if (!replacement && AllowCategoryFallback(current))
        replacement = ClientState_Category2_1407D09F0(player);
    return replacement;
}
