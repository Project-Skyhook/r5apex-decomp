// Registers shared turret, movetype, weapon slot, and flag constants in client and server script VMs.
#include "tier0/platform.h"

extern void* g_clientScriptVM; // 0x14d4d9700
extern void* g_serverScriptVM; // 0x14d4ea680
extern "C" void RegisterScriptConstant(void*, const char*, int); // 0x1410572a0

static DECOMP_FORCEINLINE void RegisterConstants(void* vm)
{
    RegisterScriptConstant(vm, "TURRET_SEARCHING", 0);
    RegisterScriptConstant(vm, "TURRET_INACTIVE", 1);
    RegisterScriptConstant(vm, "TURRET_ACTIVE", 2);
    RegisterScriptConstant(vm, "TURRET_DEPLOYING", 3);
    RegisterScriptConstant(vm, "TURRET_RETIRING", 4);
    RegisterScriptConstant(vm, "TURRET_DEAD", 5);
    RegisterScriptConstant(vm, "TURRET_SCRIPT", 6);

    RegisterScriptConstant(vm, "MOVETYPE_NONE", 0);
    RegisterScriptConstant(vm, "MOVETYPE_ISOMETRIC", 1);
    RegisterScriptConstant(vm, "MOVETYPE_WALK", 2);
    RegisterScriptConstant(vm, "MOVETYPE_STEP", 3);
    RegisterScriptConstant(vm, "MOVETYPE_FLY", 4);
    RegisterScriptConstant(vm, "MOVETYPE_FLYGRAVITY", 5);
    RegisterScriptConstant(vm, "MOVETYPE_FLY_NO_COLLIDE", 6);
    RegisterScriptConstant(vm, "MOVETYPE_VPHYSICS", 7);
    RegisterScriptConstant(vm, "MOVETYPE_PUSH", 8);
    RegisterScriptConstant(vm, "MOVETYPE_NOCLIP", 9);
    RegisterScriptConstant(vm, "MOVETYPE_OBSERVER", 10);
    RegisterScriptConstant(vm, "MOVETYPE_CUSTOM", 11);
    RegisterScriptConstant(vm, "MOVETYPE_TRAVERSE", 12);
    RegisterScriptConstant(vm, "MOVETYPE_RODEO", 13);
    RegisterScriptConstant(vm, "MOVETYPE_OPERATOR", 14);
    RegisterScriptConstant(vm, "MOVETYPE_MELEE_LUNGE", 15);
    RegisterScriptConstant(vm, "MOVETYPE_ZEROG", 16);

    RegisterScriptConstant(vm, "WT_DEFAULT", 0);
    RegisterScriptConstant(vm, "WT_SIDEARM", 1);
    RegisterScriptConstant(vm, "WT_ANTITITAN", 2);
    RegisterScriptConstant(vm, "WT_MELEE", 3);
    RegisterScriptConstant(vm, "WT_SHOULDER", 4);
    RegisterScriptConstant(vm, "WT_TITANCORE", 5);
    RegisterScriptConstant(vm, "WT_DEFENSE", 6);
    RegisterScriptConstant(vm, "WT_TACTICAL", 7);
    RegisterScriptConstant(vm, "WT_INVENTORY", 8);

    RegisterScriptConstant(vm, "AMMOSOURCE_STOCKPILE", 0);
    RegisterScriptConstant(vm, "AMMOSOURCE_POOL", 1);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_INVALID", -1);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_ANY", -2);

    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_0", 0);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_1", 1);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_2", 2);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_PRIMARY_3", 3);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_ANTI_TITAN", 4);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_0", 5);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_1", 6);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_2", 7);
    RegisterScriptConstant(vm, "WEAPON_INVENTORY_SLOT_DUALPRIMARY_3", 8);

    RegisterScriptConstant(vm, "WCAF_NONE", 0);
    RegisterScriptConstant(vm, "WCAF_ISINTERRUPTIBLE", 1);
    RegisterScriptConstant(vm, "WCAF_PLAYRAISEONCOMPLETE", 2);
    RegisterScriptConstant(vm, "WCAF_DISABLEWEAPON", 4);
    RegisterScriptConstant(vm, "WCAF_INTERRUPTIBLE_ALLOW_WHILE_SPRINTING", 8);
    RegisterScriptConstant(vm, "WCAF_TOGGLE", 16);
    RegisterScriptConstant(vm, "WCAF_KEEPMELEESTATE", 32);

    RegisterScriptConstant(vm, "WEAPON_DISABLE_FLAGS_MAIN", 1);
    RegisterScriptConstant(vm, "WEAPON_DISABLE_FLAGS_ALTHAND", 2);
    RegisterScriptConstant(vm, "WEAPON_DISABLE_FLAGS_UTILITY", 4);
    RegisterScriptConstant(vm, "WEAPON_DISABLE_FLAGS_ALL", 3);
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
