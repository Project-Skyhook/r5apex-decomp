#pragma once

#include "vscript/script_instance.h"

namespace WeaponAssetScript
{
using namespace ScriptBinding;

struct WeaponField
{
    const char* asset;
    byte reserved[6];
    u16 type;
};

using ReadField = WeaponField* (*)(WeaponField*, const char*, void*, const char*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);

template<ReadField Lookup>
static FORCEINLINE int GetAsset(VM* vm, const char* function)
{
    Value* args = vm->args;
    const char* key = args[3].stringObject;
    Value mods = args[2];
    WeaponField result;
    const char* weapon = args[1].stringObject;
    // The lookup only tests the mods pointer for presence and reuses the result slot.
    Lookup(&result, weapon + 0x40, mods.type == 0x1000001 ? nullptr : &result, key + 0x40);
    const char* asset;
    if (result.type == 0)
        asset = "";
    else if (result.type != 0x22)
    {
        Warn_1408DDB70("%s: Field %s for weapon %s is not an asset.", function, key + 0x40, weapon + 0x40);
        asset = "";
    }
    else
        asset = result.asset;
    PushAsset_141061B50(vm, asset, -1);
    return Finish(vm, 1);
}
}
