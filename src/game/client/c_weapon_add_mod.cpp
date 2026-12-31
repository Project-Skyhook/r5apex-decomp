#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "tier0/platform.h"

struct EntRemap_7e2d90;
struct MapSrc_7e2d90;
struct MapDst_7e2d90;
extern "C" void Ent_RemapBoneIndices_1407E2D90(
    EntRemap_7e2d90*, EntRemap_7e2d90*, const MapSrc_7e2d90*, const MapDst_7e2d90*);

namespace
{
struct Weapon
{
    byte pad[0x7fc];
    bool predicted;
    byte reserved[0x1684 - 0x7fd];
    unsigned baseMods, activeMods, requestedMods;
    byte pad2[0x16b8 - 0x1690];
    byte* settings;
    char name[0x1b0];
};
static_assert(sizeof(Weapon) == 0x1870, "Weapon bone map offset");

extern "C" bool g_Predicting_1423312E8;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" bool FindEntityNameIndex_1408E7080(const char*, const byte*, u32*);
extern "C" bool RefreshWeaponMods_140A58780(byte*);
extern "C" void* ClientWeapon_GetOwnerViewModel_140A39320(byte*);
}

// @decomp va=0x140a58850 size=264 symbol=AddWeaponMod_140A58850 status=cleaned name=AddWeaponMod subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void AddWeaponMod_140A58850(Weapon* weapon, const char* name)
{
    if (!g_Predicting_1423312E8)
    {
        DevWarning_8ddb70("Cannot be called from non-predicted client script");
        return;
    }
    if (!weapon->predicted)
    {
        DevWarning_8ddb70("Cannot be called on nonpredicted weapons from client script");
        return;
    }
    if (!name || !name[0])
    {
        DevWarning_8ddb70("Null string for modname");
        return;
    }
    byte* settings = weapon->settings;
    u32 index;
    if (FindEntityNameIndex_1408E7080(name, settings, PointerOps::ThroughSimd(&index)))
    {
        // Each configured mod occupies one bit in the 32-bit weapon mask.
        unsigned mods = weapon->requestedMods | IndexOps::ThroughSimd(1u << index);
        weapon->requestedMods = weapon->baseMods | mods;
        if (!RefreshWeaponMods_140A58780(reinterpret_cast<byte*>(weapon)))
        {
            DevWarning_8ddb70("Error setting mods on weapon '%s'. See console log for details.", weapon->name);
            return;
        }
        weapon->activeMods = mods;
        auto* owner = ClientWeapon_GetOwnerViewModel_140A39320(reinterpret_cast<byte*>(weapon));
        Ent_RemapBoneIndices_1407E2D90(static_cast<EntRemap_7e2d90*>(owner),
            reinterpret_cast<EntRemap_7e2d90*>(weapon), reinterpret_cast<const MapSrc_7e2d90*>(settings),
            reinterpret_cast<const MapDst_7e2d90*>(reinterpret_cast<byte*>(weapon) + sizeof(Weapon)));
    }
}
