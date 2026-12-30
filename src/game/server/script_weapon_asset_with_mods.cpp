#include "game/shared/script_weapon_asset.h"

using namespace WeaponAssetScript;
extern "C" WeaponField* ReadField_140C47E90(WeaponField*, const char*, void*, const char*);

// @decomp va=0x140c82c50 symbol=GetWeaponInfoFileKeyFieldAsset_WithMods_Global_140C82C50 size=217 status=cleaned name=sub_140c82c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetWeaponInfoFileKeyFieldAsset_WithMods_Global_140C82C50(VM* vm)
{
    return GetAsset<ReadField_140C47E90>(vm, "GetWeaponInfoFileKeyFieldAsset_WithMods_Global");
}
