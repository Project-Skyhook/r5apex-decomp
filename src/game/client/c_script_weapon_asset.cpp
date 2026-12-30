#include "game/shared/script_weapon_asset.h"

using namespace WeaponAssetScript;
extern "C" WeaponField* ReadField_1408B3D10(WeaponField*, const char*, void*, const char*);

// @decomp va=0x1408f5800 symbol=Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global_1408F5800 size=217 status=cleaned name=sub_1408f5800 subsys=client_entities
extern "C" DECOMP_NOINLINE int Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global_1408F5800(VM* vm)
{
    return GetAsset<ReadField_1408B3D10>(vm, "Client_GetWeaponInfoFileKeyFieldAsset_WithMods_Global");
}
