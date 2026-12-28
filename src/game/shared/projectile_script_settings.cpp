// @decomp-flags /d2ssa-cfg-hoist-
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" u8 PushSetting_140C73A70(VM*, VM*, int, const u8*, u8);
extern "C" const char MissingProjectileSettings_1414A6518[]; // Projectile was not created with weapon settings.

// @decomp va=0x1409e4e30 symbol=ClientProjectile_GetSettingInt status=matched name=sub_1409e4e30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingInt(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 1) != 0;
}

// @decomp va=0x1409e4ea0 symbol=ClientProjectile_GetSettingFloat status=matched name=sub_1409e4ea0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingFloat(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 2) != 0;
}

// @decomp va=0x1409e4f10 symbol=ClientProjectile_GetSettingBool status=matched name=sub_1409e4f10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingBool(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 3) != 0;
}

// @decomp va=0x1409e4f80 symbol=ClientProjectile_GetSettingVector status=matched name=sub_1409e4f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingVector(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 6) != 0;
}

// @decomp va=0x1409e4ff0 symbol=ClientProjectile_GetSettingString status=matched name=sub_1409e4ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingString(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 4) != 0;
}

// @decomp va=0x1409e5060 symbol=ClientProjectile_GetSettingAsset status=matched name=sub_1409e5060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ClientProjectile_GetSettingAsset(const u8* projectile, VM* vm)
{
    if (!projectile[0x2490])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1340, 5) != 0;
}

// @decomp va=0x140fab690 symbol=ServerProjectile_GetSettingInt status=matched name=sub_140fab690 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingInt(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 1) != 0;
}

// @decomp va=0x140fab700 symbol=ServerProjectile_GetSettingFloat status=matched name=sub_140fab700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingFloat(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 2) != 0;
}

// @decomp va=0x140fab770 symbol=ServerProjectile_GetSettingBool status=matched name=sub_140fab770 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingBool(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 3) != 0;
}

// @decomp va=0x140fab7e0 symbol=ServerProjectile_GetSettingVector status=matched name=sub_140fab7e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingVector(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 6) != 0;
}

// @decomp va=0x140fab850 symbol=ServerProjectile_GetSettingString status=matched name=sub_140fab850 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingString(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 4) != 0;
}

// @decomp va=0x140fab8c0 symbol=ServerProjectile_GetSettingAsset status=matched name=sub_140fab8c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ServerProjectile_GetSettingAsset(const u8* projectile, VM* vm)
{
    if (!projectile[0x2388])
    {
        ScriptError_1408DDB70(MissingProjectileSettings_1414A6518);
        return 0;
    }
    auto& arg = vm->args[1];
    int index = -1;
    if (arg.type & 0x4000000)
        index = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    return PushSetting_140C73A70(vm, vm, index, projectile + 0x1238, 5) != 0;
}
