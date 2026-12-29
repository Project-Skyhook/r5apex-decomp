#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: PrecacheWeaponInfoAssets.
// ---------------------------------------------------------------------------

namespace {
struct WeaponInfo;
struct AssetEntry {
    byte pad00[0x11];
    byte flags;
    byte pad12[2];
    uint16 offset;
    byte pad16[0xa];
};
struct ModSlot {
    byte bytes[8];
};
struct PackedModSlot {
    ModSlot data;
    bool present;
    byte pad009;
};
struct WeaponInfo {
    byte pad000[4];
    bool precached;
    byte pad005[0x6e4 - 5];
    char names[0xc04];
    byte fields[0x2438 - 0x12e8];
    ModSlot mods[(0x4538 - 0x2438) / 8];
    uint32 modCount;
    byte pad453c[4];
    PackedModSlot specialMods[3];
};
struct ModelInfo;
struct ResourceSystem;
struct ModelMethods {
    void* pad00[2];
    int (*Precache)(ModelInfo*, const char*);
};
struct ResourceMethods {
    void* pad00[8];
    void (*Precache)(ResourceSystem*, void*, const char*, int, void*);
};
struct ModelInfo { ModelMethods* methods; };
struct ResourceSystem { ResourceMethods* methods; };
extern "C" const byte g_WeaponAssets_164C68DA0[];
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" ResourceSystem* g_ResourceSystem_14D414768;
extern "C" void PrecacheOther_1405B9410(const char*);
extern "C" void PrecacheWeaponMod_1408EA030(WeaponInfo*, ModSlot*);
extern "C" void LinkWeaponMod_1408E9F90(WeaponInfo*, ModSlot*);

static FORCEINLINE const AssetEntry& AssetAt(const byte* table, uintp offset) {
    return *reinterpret_cast<const AssetEntry*>(table + offset);
}
}

// @decomp va=0x1408ea130 symbol=PrecacheWeaponInfoAssets status=cleaned name=PrecacheWeaponInfoAssets subsys=client_entities
extern "C" void PrecacheWeaponInfoAssets(WeaponInfo* weapon) {
    if (weapon->precached)
        return;
    const byte* table = g_WeaponAssets_164C68DA0;
    const int64 zero = 0;
    uintp offset = 0x74c0;
    do {
        const AssetEntry& asset = AssetAt(table, offset);
        const char* name = *reinterpret_cast<const char* const*>(weapon->fields + asset.offset);
        if (*name == zero) {
            offset += sizeof(AssetEntry);
            continue;
        }
        const byte flags = asset.flags;
        if (flags & 4) {
            PrecacheOther_1405B9410(name);
        } else if (flags & 8) {
            g_ResourceSystem_14D414768->methods->Precache(g_ResourceSystem_14D414768, nullptr, name, -1, nullptr);
        } else if (flags & 16) {
            g_ModelInfo_14D413E20->methods->Precache(g_ModelInfo_14D413E20, name);
        }
        offset += sizeof(AssetEntry);
    } while (offset < 0x7b00);

    if (weapon->specialMods[0].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[0].data);
    if (weapon->specialMods[1].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[1].data);
    if (weapon->specialMods[2].present)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->specialMods[2].data);
    for (uint32 index = zero; index < weapon->modCount; ++index)
        PrecacheWeaponMod_1408EA030(weapon, &weapon->mods[index]);

    for (uintp modelOffset = 0x7460; modelOffset <= 0x74a0; modelOffset += sizeof(AssetEntry)) {
        const AssetEntry& asset = AssetAt(table, modelOffset);
        const uint16 nameOffset = *reinterpret_cast<const uint16*>(weapon->fields + asset.offset);
        if (nameOffset)
            g_ModelInfo_14D413E20->methods->Precache(g_ModelInfo_14D413E20, weapon->names + nameOffset);
    }

    if (weapon->specialMods[0].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[0].data);
    if (weapon->specialMods[1].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[1].data);
    if (weapon->specialMods[2].present)
        LinkWeaponMod_1408E9F90(weapon, &weapon->specialMods[2].data);
    for (uint32 index = zero; index < weapon->modCount; ++index)
        LinkWeaponMod_1408E9F90(weapon, &weapon->mods[index]);
    weapon->precached = true;
}
