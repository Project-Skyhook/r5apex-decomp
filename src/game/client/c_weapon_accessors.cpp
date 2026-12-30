#include "tier0/platform.h"

namespace
{
struct WeaponData
{
    byte pad[0x268];
    int ammoType;
};

struct Weapon
{
    byte pad[0x16b8];
    WeaponData* data;
};

struct WeaponEntry
{
    byte pad[0x20];
    int key;
};

extern "C" byte g_DataDesc_14233BFA0;
}

struct ClientClass;
extern "C" ClientClass g_C_TEProjectileTrail_Class_141F07528;

// @decomp va=0x1409e7820 symbol=TEProjectileTrail_GetClientClass status=cleaned name=C_TEProjectileTrail::GetClientClass subsys=weapons_and_combat
extern "C" ClientClass* TEProjectileTrail_GetClientClass()
{
    return &g_C_TEProjectileTrail_Class_141F07528;
}

// @decomp va=0x1409eec40 symbol=WeaponEntryKey status=cleaned name=WeaponEntryKey subsys=weapons_and_combat
extern "C" int WeaponEntryKey(const WeaponEntry* const* entry)
{
    return (*entry)->key;
}

// @decomp va=0x140a0bc80 symbol=ZiplineEnd_GetScriptDesc status=cleaned name=C_ZiplineEnd::GetScriptDesc subsys=weapons_and_combat
extern "C" void* ZiplineEnd_GetScriptDesc()
{
    return &g_DataDesc_14233BFA0;
}

// @decomp va=0x140a5a700 symbol=EntityQuery_140A5A700 status=cleaned name=C_WeaponX::GetAmmoType subsys=weapons_and_combat
extern "C" int EntityQuery_140A5A700(void* entity)
{
    return static_cast<Weapon*>(entity)->data->ammoType;
}

// @decomp va=0x140a6de50 symbol=IconPanelClassName_140A6DE50 status=cleaned name=CIconPanel::GetClassName subsys=weapons_and_combat
extern "C" const char* IconPanelClassName_140A6DE50()
{
    return "CIconPanel";
}
