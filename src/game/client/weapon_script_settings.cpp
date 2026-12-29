#include "tier0/platform.h"
#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client weapon script bindings: typed weapon setting getters.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;
extern "C" u8 PushSetting_140C73A70(VM*, VM*, int, const u8*, u8);

// @decomp va=0x140a58c50 symbol=ClientWeapon_GetSettingInt status=cleaned name=ClientWeapon_GetSettingInt subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingInt(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 1) != 0;
}

// @decomp va=0x140a58d30 symbol=ClientWeapon_GetSettingFloat status=cleaned name=ClientWeapon_GetSettingFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingFloat(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 2) != 0;
}

// @decomp va=0x140a58d80 symbol=ClientWeapon_GetSettingBool status=cleaned name=ClientWeapon_GetSettingBool subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingBool(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 3) != 0;
}

// @decomp va=0x140a58dd0 symbol=ClientWeapon_GetSettingVector status=cleaned name=ClientWeapon_GetSettingVector subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingVector(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 6) != 0;
}

// @decomp va=0x140a58e20 symbol=ClientWeapon_GetSettingString status=cleaned name=ClientWeapon_GetSettingString subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingString(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 4) != 0;
}

// @decomp va=0x140a58e70 symbol=ClientWeapon_GetSettingAsset status=cleaned name=ClientWeapon_GetSettingAsset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientWeapon_GetSettingAsset(const u8* weapon, VM* vm)
{
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, weapon + 0x1870, 5) != 0;
}
