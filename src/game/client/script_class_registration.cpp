#include "game/shared/script_class_registration.h"

// ---------------------------------------------------------------------------
// Source Engine client script binding helpers: script class registration routines.
// ---------------------------------------------------------------------------

using namespace ScriptClasses;

extern "C" Descriptor g_Descriptor_141F1F350;
extern "C" Descriptor g_Descriptor_141F1F790;
extern "C" Descriptor g_Descriptor_141F23E90;
extern "C" Descriptor g_Descriptor_141F257B0;
extern "C" Descriptor g_Descriptor_141F25C90;
extern "C" Descriptor g_Descriptor_141F29640;
extern "C" Descriptor g_Descriptor_14231FF90;
extern "C" Descriptor g_Descriptor_14232B680;
extern "C" bool g_Initialized_16A293200;
extern "C" bool g_Initialized_16A297FC8;
extern "C" bool g_Initialized_16A298F98;
extern "C" bool g_Initialized_16A2A9880;
extern "C" bool g_Initialized_16A2E7660;
extern "C" int SQ_EntityInt_14069C4B0(ScriptNumeric::VM* vm);
extern "C" int SQ_EntityInt_1406A6060(ScriptNumeric::VM* vm);
extern "C" int SQ_EntityInt_1408FB740(ScriptNumeric::VM* vm);
extern "C" s32 SQ_ClientEnt_bool0_6a6110(SQVM_CEG* vm);
extern "C" s32 SQ_ClientEnt_str0_69c560(SQVM_CEG* vm);

// @decomp va=0x14063ebd0 symbol=RegisterScriptClass_14063EBD0 status=cleaned name=RegisterScriptClass_14063EBD0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptClass_14063EBD0()
{
    RegisterClass(g_Initialized_16A298F98, g_Descriptor_141F25C90, g_Descriptor_141F257B0,
                  "C_NPC_Dropship", "Dropship", "IsJetWakeFXEnabled",
                  "", SQ_ClientEnt_bool0_6a6110, 6);
}

// @decomp va=0x14063f830 symbol=RegisterScriptClass_14063F830 status=cleaned name=RegisterScriptClass_14063F830 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptClass_14063F830()
{
    RegisterClass(g_Initialized_16A293200, g_Descriptor_141F29640, g_Descriptor_141F257B0,
                  "C_NPC_Titan", "Titan", "GetCanStand",
                  "Get the canStand set from the server for this npc titan.", SQ_EntityInt_1406A6060, 5);
}

// @decomp va=0x140696590 symbol=RegisterScriptClass_140696590 status=cleaned name=RegisterScriptClass_140696590 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptClass_140696590()
{
    RegisterClass(g_Initialized_16A297FC8, g_Descriptor_141F23E90, g_Descriptor_141F1F350,
                  "C_DeathBoxProp", "Death Box Prop", "GetCustomOwnerName",
                  "", SQ_ClientEnt_str0_69c560, 34);
}

// @decomp va=0x1406968f0 symbol=RegisterScriptClass_1406968F0 status=cleaned name=RegisterScriptClass_1406968F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptClass_1406968F0()
{
    RegisterClass(g_Initialized_16A2A9880, g_Descriptor_141F1F790, g_Descriptor_141F1F350,
                  "C_ShieldProp", "Shield Prop", "GetImpactEffectColorID",
                  "Gets the ID of the impact color used for the shield.", SQ_EntityInt_14069C4B0, 5);
}

// @decomp va=0x140896780 symbol=RegisterScriptClass_140896780 status=cleaned name=RegisterScriptClass_140896780 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptClass_140896780()
{
    RegisterClass(g_Initialized_16A2E7660, g_Descriptor_14232B680, g_Descriptor_14231FF90,
                  "DoorMover_Client", "Script Mover", "GetDoorFlags",
                  "Gets door flags. Really just a networked int.", SQ_EntityInt_1408FB740, 5);
}
