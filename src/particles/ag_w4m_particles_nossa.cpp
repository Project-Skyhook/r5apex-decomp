// @decomp-flags /d2SSAOptimizer-
// Server entity inventory lookup by weapon category.
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Entry { Entity* entity; u32 serial; u8 reserved[0x24]; };
static_assert(sizeof(Entry) == 0x30, "Entry size");
struct WeaponData { u8 gap[0x264]; int category; };
struct WeaponInfo { u8 gap[16]; WeaponData* data; };
struct Methods { void* gap[0xA18 / 8]; bool (*accept)(Entity*, Entity*, int); };
struct Inventory { u32 normal[9]; };
struct Entity
{
    Methods* methods;
    u8 gap1[0x1688];
    Inventory inventory;
    u8 gap2[0x2948 - 0x16b4];
    u16 weaponIndex;
};
} // namespace

extern "C" Entry g_EntInfos_14241F1A8[];
extern "C" WeaponInfo* g_Weapons_142391238;

// @decomp va=0x140b548e0 symbol=ParticleEnt_FindWeaponCategory2_140B548E0 status=cleaned name=ParticleEnt_FindWeaponCategory2 subsys=particles
extern "C" DECOMP_NOINLINE Entity* ParticleEnt_FindWeaponCategory2_140B548E0(Entity* self)
{
    for (s64 slot = 0; slot < 9; ++slot)
    {
        int i = int(slot);
        if (u32(i) >= 9)
            continue;
        u32 handle = self->inventory.normal[i];
        if (handle == ~0u)
            continue;
        u16 idx = u16(handle);
        if (g_EntInfos_14241F1A8[idx].serial != (handle >> 16))
            continue;
        Entity* weapon = g_EntInfos_14241F1A8[idx].entity;
        if (weapon && g_Weapons_142391238[weapon->weaponIndex].data->category == 2 &&
            self->methods->accept(self, weapon, 0))
            return weapon;
    }
    return nullptr;
}
