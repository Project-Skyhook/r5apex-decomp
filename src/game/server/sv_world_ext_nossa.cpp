// Server get weapon info file key field asset global.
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

extern "C" WeaponField* ReadField_140C47E90(WeaponField*, const char*, void*, const char*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
}

// @decomp va=0x140c82d30 symbol=GetWeaponInfoFileKeyFieldAsset_Global_140C82D30 status=cleaned name=GetWeaponInfoFileKeyFieldAsset_Global subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetWeaponInfoFileKeyFieldAsset_Global_140C82D30(VM* vm)
{
    const char* key = vm->args[2].stringObject;
    const char* weapon = vm->args[1].stringObject;
    WeaponField result;
    ReadField_140C47E90(&result, weapon + 0x40, nullptr, key + 0x40);
    const char* asset;
    if (result.type == 0)
        asset = "";
    else if (result.type != 0x22)
    {
        Warn_1408DDB70("%s: Field %s for weapon %s is not an asset.", "GetWeaponInfoFileKeyFieldAsset_Global", key + 0x40, weapon + 0x40);
        asset = "";
    }
    else
        asset = result.asset;
    PushAsset_141061B50(vm, asset, -1);
    return Finish(vm, 1);
}
