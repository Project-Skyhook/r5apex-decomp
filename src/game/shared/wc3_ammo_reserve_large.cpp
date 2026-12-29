// Source Engine game/shared: Weapon_AddReserve implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponAmmo
{
struct Globals
{
    u8 pad[0x78];
    short* flags;
};
extern Globals* g_Globals_14D4EC368;

struct Weapon
{
    u8 pad[0x58];
    short index;
    u8 pad2[0x1224 - 0x5a];
    u32 clip;
    u32 ammo;
    u8 pad3[0x1acc - 0x122c];
    int capacity;
    u8 pad4[8];
    int limit;
};
}
using namespace WeaponAmmo;

// @decomp va=0x14101dbc0 symbol=Weapon_AddReserve_14101DBC0 status=cleaned name=Weapon_AddReserve subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 Weapon_AddReserve_14101DBC0(Weapon* weapon, void*, u32 count)
{
    u32 current = weapon->ammo;
    int rawCapacity = weapon->capacity;
    u32 capacity = 0;
    if (rawCapacity > 0)
        capacity = rawCapacity;
    u32 available = current > capacity ? 0 : capacity - current;
    u32 added = count < available ? count : available;
    short index = weapon->index;
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
    weapon->ammo += added;
    return added;
}
