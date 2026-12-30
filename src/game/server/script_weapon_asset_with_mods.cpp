#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;

struct WeaponField
{
    const char* asset;
    byte reserved[6];
    u16 type;
};

extern "C" WeaponField* ReadField_140C47E90(WeaponField*, const char*, void*, const char*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
}

// @decomp va=0x140c82c50 symbol=GetWeaponInfoFileKeyFieldAsset_WithMods_Global_140C82C50 size=217 status=cleaned name=sub_140c82c50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetWeaponInfoFileKeyFieldAsset_WithMods_Global_140C82C50(VM* vm)
{
    Value* args = vm->args;
    const char* key = args[3].stringObject;
    Value mods = args[2];
    WeaponField result;
    const char* weapon = args[1].stringObject;
    // The lookup only tests the mods pointer for presence and reuses the result slot.
    ReadField_140C47E90(&result, weapon + 0x40, mods.type == 0x1000001 ? nullptr : &result, key + 0x40);
    const char* asset;
    if (result.type == 0)
        asset = "";
    else if (result.type != 0x22)
    {
        Warn_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_WithMods_Global", key + 0x40, weapon + 0x40);
        asset = "";
    }
    else
        asset = result.asset;
    PushAsset_141061B50(vm, asset, -1);
    return Finish(vm, 1);
}
