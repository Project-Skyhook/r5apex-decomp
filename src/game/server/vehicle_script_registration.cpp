// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "vscript/server_script_binding.h"

using namespace ServerScriptBinding;

extern "C" bool g_Registered_16A33D830;
extern "C" ScriptClassDesc g_Class_1427BC800;
extern "C" ScriptClassDesc g_Base_1423A2C40;
extern "C" ScriptClassDesc g_Next_1423A31D8;
extern "C" s32 SQ_ServerDispatch_ent_vm_0x140e5dbe0(void*);
extern "C" s32 GetVector_140E64FA0(void*);
extern "C" s32 SQ_ServerEnt_vec1_0x140e65070(void*);
extern "C" s32 SQEnt_HasNonZeroFloat1218_SSN4(void*);
extern "C" s32 SQ_ServerEnt_void0_0x140e65160(void*);
extern "C" s32 SQ_UpdateNetState_E651B0(void*);
extern "C" s32 SQ_Server_SetNetVec3_56C(void*);
extern "C" s32 SQ_ServerEnt_void0_0x140e65340(void*);
extern "C" s32 SQ_ServerEntMulti_int3_0x140e65390(void*);
extern "C" s32 SQ_EntInt3Bool1_0x140e65430(void*);
extern "C" s32 SQ_EntInt3Bool0_0x140e654d0(void*);
extern "C" s32 ScriptEntity_140E65570(void*);
extern "C" s32 ScriptEntity_140E655F0(void*);
extern "C" s32 ScriptEntity_140E65670(void*);
extern "C" s32 SQ_SetNetworkInteger_140E656F0(void*);
extern "C" s32 SQ_SetNetworkFlag_140E65790(void*);
extern "C" s32 SQ_SetNetworkFlag_140E65830(void*);
extern "C" s32 SQ_ServerProp_bit0_get_0x140e658d0(void*);
extern "C" s32 SQ_EntityInt_140E65930(void*);
extern "C" s32 SQ_TestInstance_140E659E0(void*);
extern "C" s32 SQ_GetLinkedEntity_140e65a60(void*);
extern "C" s32 SQ_TestInstance_140E65AF0(void*);
extern "C" s32 SQ_ApplyInstance_140E65B70(void*);
extern "C" s32 Adapter_140E65BF0(void*);
extern "C" s32 SQ_ServerEnt_void0_0x140e65cb0(void*);
extern "C" s32 SQ_ApplyInstance_140E65D00(void*);

// @decomp va=0x140e3b1f0 symbol=RegisterPlayerVehicleScriptClass status=cleaned name=CPlayerVehicle::RegisterScriptClass subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterPlayerVehicleScriptClass()
{
    if (g_Registered_16A33D830)
        return;
    g_Registered_16A33D830 = true;
    ScriptClassDesc& desc = g_Class_1427BC800;
    desc.m_pszDescription = "Player Vehicle";
    desc.m_pszScriptName = "CPlayerVehicle";
    desc.m_pszClassName = "CPlayerVehicle";
    desc.m_pBaseClass = &g_Base_1423A2C40;
    desc.m_pNext = &g_Next_1423A31D8;
    u64 hash = 0;
    for (const char* p = "CPlayerVehicle"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    SQ_InsertHashPair(hash, reinterpret_cast<u64>(&desc));

    {
        ScriptFuncBinding& b = desc.m_Functions.Append<false>();
        b.m_pszScriptName = "VehicleSetDriver";
        b.m_pszDescription = "Will also activate the vehicle";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_VehicleSetDriver";
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(13);
        b.m_pAdapter = (void*)&SQ_ApplyInstance_140E65D00;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<false>();
        b.m_pszScriptName = "VehicleRemoveDriver";
        b.m_pszFunction = "VehicleRemoveDriver";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_ServerEnt_void0_0x140e65cb0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.Append<false>();
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "VehicleIsDriver";
        b.m_pszFunction = "VehicleIsDriver";
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ParamTypeVec* pv = &b.m_ParamVec;
        pv->m_nGrowSize = 1;
        EnsureCapacity_140317430(pv, 1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&Adapter_140E65BF0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.Append<false>();
        b.m_pszScriptName = "VehicleAddPassenger";
        b.m_pszDescription = "Will also activate the vehicle";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_VehicleAddPassenger";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(13);
        b.m_pAdapter = (void*)&SQ_ApplyInstance_140E65B70;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.Append<true>();
        b.m_pszDescription = "Returns true if removed passenger successfully";
        ClearParamTypes(b);
        b.m_pszScriptName = "VehicleRemovePassenger";
        b.m_pszFunction = "Script_VehicleRemovePassenger";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddParameter(13);
        b.m_pAdapter = (void*)&SQ_TestInstance_140E65AF0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.AppendIndexed<true>();
        b.m_pszScriptName = "VehicleGetDriver";
        b.m_pszFunction = "Script_VehicleGetDriver";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
        b.m_pAdapter = (void*)&SQ_GetLinkedEntity_140e65a60;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszDescription = "Checks driver and passengers";
        ClearParamTypes(b);
        b.m_pszScriptName = "IsPlayerInVehicle";
        b.m_pszFunction = "Script_IsPlayerInVehicle";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(13);
        b.m_pAdapter = (void*)&SQ_TestInstance_140E659E0;
    }
    {
        ScriptFuncBinding& b = desc.m_ManualFunctions.m_pMemory[desc.m_ManualFunctions.AddToTail<false, false>()];
        b.m_pszDescription = "Get array of all players in this vehicle";
        b.m_pszReturnType = "array<entity>";
        b.m_pszScriptName = "VehicleGetPlayerArray";
        b.m_pszFunction = "Script_VehicleGetPlayerArray";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_ServerDispatch_ent_vm_0x140e5dbe0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<true, false>()];
        b.m_pszDescription = "Does not include driver";
        b.m_pszScriptName = "VehicleGetPlayerCount";
        b.m_pszFunction = "VehicleGetPlayerCount";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        b.m_pAdapter = (void*)&SQ_EntityInt_140E65930;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[desc.m_Functions.AddToTail<false, false>()];
        b.m_pszScriptName = "VehicleGetLaunchable";
        b.m_pszDescription = "Determines whether driver can launch the drop pod in aiming mode";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pszFunction = "VehicleGetLaunchable";
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&SQ_ServerProp_bit0_get_0x140e658d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Determines whether driver can launch the drop pod in aiming mode";
        ClearParamTypes(b);
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "VehicleSetLaunchable";
        b.m_pszFunction = "VehicleSetLaunchable";
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E65830;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the vehicle to be script controlled and have no predicted controls";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehicleSetScriptControlled";
        b.m_pszFunction = "VehicleSetScriptControlled";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(6);
        b.m_pAdapter = (void*)&SQ_SetNetworkFlag_140E65790;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the type of vehicle this is for movement";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehicleSetType";
        b.m_pszFunction = "VehicleSetType";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_SetNetworkInteger_140E656F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays a sound on a given entity for all players in the vehicle. Unreliable (may be dropped if network traffic is too high).";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlaySoundOnEntityForOccupants";
        b.m_pszFunction = "Script_VehiclePlaySoundOnEntityForOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&ScriptEntity_140E65670;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays a sound on a given entity for all players in the vehicle. Reliable (will keep sending sound command until client receives it).";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlayReliableSoundOnEntityForOccupants";
        b.m_pszFunction = "Script_VehiclePlayReliableSoundOnEntityForOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&ScriptEntity_140E655F0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays a sound on a given entity for all players not in the vehicle";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlaySoundOnEntityForNonOccupants";
        b.m_pszFunction = "VehiclePlaySoundOnEntityForNonOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 2);
        b.m_ParamVec.AddToTail(13);
        b.m_ParamVec.AddToTail(34);
        b.m_pAdapter = (void*)&ScriptEntity_140E65570;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays particle effect on the vehicle for all players in the vehicle. Unreliable (may be dropped if network traffic is too high).";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlayParticleEffectForOccupants";
        b.m_pszFunction = "Script_VehiclePlayParticleEffectForOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 3);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_EntInt3Bool0_0x140e654d0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays particle effect on the vehicle for all players in the vehicle. Reliable (will keep sending command until client receives it).";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlayReliableParticleEffectForOccupants";
        b.m_pszFunction = "Script_VehiclePlayReliableParticleEffectForOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 3);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_EntInt3Bool1_0x140e65430;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Plays particle effect on the vehicle for all players not in the vehicle";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehiclePlayParticleEffectForNonOccupants";
        b.m_pszFunction = "VehiclePlayParticleEffectForNonOccupants";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 3);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_ParamVec.AddToTail(5);
        b.m_pAdapter = (void*)&SQ_ServerEntMulti_int3_0x140e65390;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Removes all players (driver AND passengers)";
        b.m_pszScriptName = "VehicleRemoveAllPlayers";
        b.m_pszFunction = "VehicleRemoveAllPlayers";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_ServerEnt_void0_0x140e65340;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the view offset vector from camera to vehicle";
        b.m_nParamTypesAddress = 0;
        b.m_pszScriptName = "VehicleSetViewOffset";
        b.m_pszFunction = "Script_VehicleSetViewOffset";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&SQ_Server_SetNetVec3_56C;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Stops the vehicle from updating (stops movement, aiming, etc)";
        b.m_pszScriptName = "VehicleDeactivate";
        b.m_pszFunction = "Script_VehicleDeactivate";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_UpdateNetState_E651B0;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Forces the vehicle to be launched. MUST have driver to call this";
        b.m_pszScriptName = "VehicleForceLaunch";
        b.m_pszFunction = "Script_VehicleForceLaunch";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&SQ_ServerEnt_void0_0x140e65160;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Returns true if the vehicle has been launched";
        b.m_pszScriptName = "VehicleHasLaunched";
        b.m_pszFunction = "Script_VehicleHasLaunched";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        b.m_pAdapter = (void*)&SQEnt_HasNonZeroFloat1218_SSN4;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Sets the local eye angles of a vehicle";
        b.m_pszScriptName = "Vehicle_SetEyeAngles";
        b.m_pszFunction = "Script_Vehicle_SetEyeAngles";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_ParamVec.m_nGrowSize = 1;
        EnsureCapacity_140317430(&b.m_ParamVec, 1);
        b.m_ParamVec.AddToTail(3);
        b.m_pAdapter = (void*)&SQ_ServerEnt_vec1_0x140e65070;
    }
    {
        ScriptFuncBinding& b = desc.m_Functions.m_pMemory[ScriptFuncVec_AddToTail(&desc.m_Functions)];
        b.m_pszDescription = "Gets the internal speed of the vehicle";
        b.m_pszScriptName = "GetVehicleVelocity";
        b.m_pszFunction = "Script_GetVehicleVelocity";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
        b.m_pAdapter = (void*)&GetVector_140E64FA0;
    }
}
