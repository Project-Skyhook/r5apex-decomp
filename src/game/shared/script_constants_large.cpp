// Registers shared turret, movetype, weapon slot, and flag constants in client and server script VMs.
#include "tier0/platform.h"
#include "vscript/script_constant.h"

extern void* g_clientScriptVM; // 0x14d4d9700
extern void* g_serverScriptVM; // 0x14d4ea680

static DECOMP_FORCEINLINE void RegisterConstants(void* vm)
{
    ScriptNative::RegisterConstant(vm, "TURRET_SEARCHING", 0);
    ScriptNative::RegisterConstant(vm, "TURRET_INACTIVE", 1);
    ScriptNative::RegisterConstant(vm, "TURRET_ACTIVE", 2);
    ScriptNative::RegisterConstant(vm, "TURRET_DEPLOYING", 3);
    ScriptNative::RegisterConstant(vm, "TURRET_RETIRING", 4);
    ScriptNative::RegisterConstant(vm, "TURRET_DEAD", 5);
    ScriptNative::RegisterConstant(vm, "TURRET_SCRIPT", 6);

    ScriptNative::RegisterConstant(vm, "MOVETYPE_NONE", 0);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_ISOMETRIC", 1);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_WALK", 2);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_STEP", 3);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_FLY", 4);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_FLYGRAVITY", 5);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_FLY_NO_COLLIDE", 6);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_VPHYSICS", 7);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_PUSH", 8);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_NOCLIP", 9);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_OBSERVER", 10);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_CUSTOM", 11);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_TRAVERSE", 12);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_RODEO", 13);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_OPERATOR", 14);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_MELEE_LUNGE", 15);
    ScriptNative::RegisterConstant(vm, "MOVETYPE_ZEROG", 16);

    ScriptNative::RegisterConstant(vm, "WT_DEFAULT", 0);
    ScriptNative::RegisterConstant(vm, "WT_SIDEARM", 1);
    ScriptNative::RegisterConstant(vm, "WT_ANTITITAN", 2);
    ScriptNative::RegisterConstant(vm, "WT_MELEE", 3);
    ScriptNative::RegisterConstant(vm, "WT_SHOULDER", 4);
    ScriptNative::RegisterConstant(vm, "WT_TITANCORE", 5);
    ScriptNative::RegisterConstant(vm, "WT_DEFENSE", 6);
    ScriptNative::RegisterConstant(vm, "WT_TACTICAL", 7);
    ScriptNative::RegisterConstant(vm, "WT_INVENTORY", 8);

    ScriptNative::RegisterConstant(vm, "AMMOSOURCE_STOCKPILE", 0);
    ScriptNative::RegisterConstant(vm, "AMMOSOURCE_POOL", 1);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_INVALID", -1);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_ANY", -2);

    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_0", 0);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_1", 1);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_2", 2);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_3", 3);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_ANTI_TITAN", 4);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_0", 5);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_1", 6);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_2", 7);
    ScriptNative::RegisterConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_3", 8);

    ScriptNative::RegisterConstant(vm, "WCAF_NONE", 0);
    ScriptNative::RegisterConstant(vm, "WCAF_ISINTERRUPTIBLE", 1);
    ScriptNative::RegisterConstant(vm, "WCAF_PLAYRAISEONCOMPLETE", 2);
    ScriptNative::RegisterConstant(vm, "WCAF_DISABLEWEAPON", 4);
    ScriptNative::RegisterConstant(vm, "WCAF_INTERRUPTIBLE_ALLOW_WHILE_SPRINTING", 8);
    ScriptNative::RegisterConstant(vm, "WCAF_TOGGLE", 16);
    ScriptNative::RegisterConstant(vm, "WCAF_KEEPMELEESTATE", 32);

    ScriptNative::RegisterConstant(vm, "WEAPON_DISABLE_FLAGS_MAIN", 1);
    ScriptNative::RegisterConstant(vm, "WEAPON_DISABLE_FLAGS_ALTHAND", 2);
    ScriptNative::RegisterConstant(vm, "WEAPON_DISABLE_FLAGS_UTILITY", 4);
    ScriptNative::RegisterConstant(vm, "WEAPON_DISABLE_FLAGS_ALL", 3);
}

// @decomp va=0x1408d3cb0 symbol=Client_RegisterScriptConstants status=cleaned name=Client_RegisterScriptConstants subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_RegisterScriptConstants()
{
    RegisterConstants(g_clientScriptVM);
}

// @decomp va=0x140c671c0 symbol=Server_RegisterScriptConstants status=cleaned name=Server_RegisterScriptConstants subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_RegisterScriptConstants()
{
    RegisterConstants(g_serverScriptVM);
}
