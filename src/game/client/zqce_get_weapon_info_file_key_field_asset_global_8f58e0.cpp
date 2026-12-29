// Client weapons: reads an asset field from a weapon info key table with type checking.
// @decomp-flags /d2SSAOptimizer-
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

extern "C" WeaponField* ReadField_1408B3D10(WeaponField*, const char*, void*, const char*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
}

// @decomp va=0x1408f58e0 symbol=GetWeaponInfoFileKeyFieldAsset_Global_1408F58E0 status=cleaned name=GetWeaponInfoFileKeyFieldAsset_Global subsys=client_entities
extern "C" DECOMP_NOINLINE int GetWeaponInfoFileKeyFieldAsset_Global_1408F58E0(VM* vm)
{
    const char* key = vm->args[2].stringObject;
    const char* weapon = vm->args[1].stringObject;
    WeaponField result;
    ReadField_1408B3D10(&result, weapon + 0x40, nullptr, key + 0x40);
    const char* asset;
    if (result.type == 0)
        asset = "";
    else if (result.type != 0x22)
    {
        Warn_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_Global", key + 0x40, weapon + 0x40);
        asset = "";
    }
    else
        asset = result.asset;
    PushAsset_141061B50(vm, asset, -1);
    return Finish(vm, 1);
}
