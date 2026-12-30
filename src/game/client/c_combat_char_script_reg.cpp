#include "vscript/client_script_class.h"

using ClientScript::g_ClientCombatCharacterClassDesc_1422B4510;
using ClientScript::g_ClientAnimatingClassDesc_141F2E810;

// ---------------------------------------------------------------------------
// Script_RegisterClientCombatCharacterClassFuncs
// ---------------------------------------------------------------------------

namespace CombatCharScriptReg
{

using ServerScriptBinding::ScriptFuncBinding;
using ServerScriptBinding::ScriptClassDesc;
using ScriptFuncVec = ServerScriptBinding::CUtlVector<ScriptFuncBinding>;

struct MemFnPtr
{
    void* m_pFn;
    s64   m_nAdj;
    s32   m_nVtblOffset;
    s32   m_nPad;
};

} // namespace CombatCharScriptReg

using namespace CombatCharScriptReg;

extern "C"
{
    extern bool g_ClientCombatCharacterRegistered_16A292838;
    void ScriptBinding_Deduce_140698220(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140698290(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140698d50(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_1406993d0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_1406995a0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699850(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699960(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699a50(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699af0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699bb0(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void ScriptBinding_Deduce_140699c20(ScriptFuncBinding* b, s32 flags, MemFnPtr fn);
    void MemberFn_ClearOffhand();
    void MemberFn_PlayerMelee_ExecutionStartTarget();
    void MemberFn_PlayerMelee_ExecutionStartAttacker();
    void MemberFn_IsSwitching();
    void MemberFn_GetActiveWeapon();
    void MemberFn_GetLatestPrimaryWeapon();
    void MemberFn_GetLatestPrimaryWeaponForIndexZeroOrOne();
    void MemberFn_IsUsingOffhandWeapon();
    void MemberFn_GetSelectedWeapon();
    void MemberFn_SetSelectedOffhand();
    void MemberFn_GetNormalWeapon();
    void MemberFn_GetOffhandWeapon();
    void MemberFn_IsWeaponSlotDisabled();
    void MemberFn_OffsetPositionFromView();
    void MemberFn_OffsetFromViewAngles();
    void MemberFn_GetActiveWeaponPrimaryAmmoLoaded();
    void MemberFn_PhaseShiftBegin();
    void MemberFn_CanUseSharedEnergy();
    void MemberFn_AddSharedEnergy();
    void MemberFn_TakeSharedEnergy();
    void MemberFn_SetSharedEnergyTotal();
    void MemberFn_SetSharedEnergyRegenRate();
    void MemberFn_SetSharedEnergyRegenDelay();
    void MemberFn_SetSharedEnergyPenaltyDuration();
    void MemberFn_SetSharedEnergyLockoutThreshold();
    void Adapter_GetAllActiveWeapons();
    void Adapter_GetMainWeapons();
    void Adapter_GetOffhandWeapons();
    void Adapter_TraceToLocalPlayer();
    void Adapter_SetSharedEnergyLockoutThreshold();
    void Adapter_SetSharedEnergyPenaltyDuration();
    void Adapter_GetSharedEnergyRegenDelay();
    void Adapter_SetSharedEnergyRegenDelay();
    void Adapter_GetSharedEnergyRegenRate();
    void Adapter_SetSharedEnergyRegenRate();
    void Adapter_GetSharedEnergyTotal();
    void Adapter_SetSharedEnergyTotal();
    void Adapter_GetSharedEnergyCount();
    void Adapter_CanUseSharedEnergy();
    void Adapter_TakeSharedEnergy();
    void Adapter_AddSharedEnergy();
    void Adapter_GetLastFiredTime();
    void Adapter_GetPlayerOrNPCViewVector();
    void Adapter_GetEntityAtPhaseShiftExitPosition();
    void Adapter_PhaseShiftTimePassed();
    void Adapter_PhaseShiftTimeRemaining();
    void Adapter_PhaseShiftCancel();
    void Adapter_DisablePhaseShiftFlags();
    void Adapter_EnablePhaseShiftFlags();
    void Adapter_PhaseShiftBegin();
    void Adapter_IsPhaseShiftedOrPending();
    void Adapter_GetTitanSoul();
    void Adapter_PlayerMelee_ExecutionEndTarget();
    void Adapter_PlayerMelee_ExecutionEndAttacker();
    void Adapter_PlayerMelee_ExecutionStartTarget();
    void Adapter_PlayerMelee_ExecutionStartAttacker();
    void Adapter_TraceToLocalPlayerSimple();
    void Adapter_GetActiveWeaponPrimaryAmmoLoaded();
    void Adapter_OffsetFromViewAngles();
    void Adapter_OffsetPositionFromView();
    void Adapter_ContextAction_ClearBeingRevived();
    void Adapter_ContextAction_SetBeingRevived();
    void Adapter_ContextAction_ClearReviving();
    void Adapter_ContextAction_SetReviving();
    void Adapter_ContextAction_ClearFastball();
    void Adapter_ContextAction_SetFastball();
    void Adapter_ContextAction_ClearInVehicle();
    void Adapter_ContextAction_SetInVehicle();
    void Adapter_ContextAction_ClearBusy();
    void Adapter_ContextAction_SetBusy();
    void Adapter_ContextAction_IsBeingRevived();
    void Adapter_ContextAction_IsReviving();
    void Adapter_ContextAction_IsFastball();
    void Adapter_ContextAction_IsZipline();
    void Adapter_ContextAction_IsInVehicle();
    void Adapter_ContextAction_IsRodeo();
    void Adapter_ContextAction_IsRequisitionBattery();
    void Adapter_ContextAction_IsMeleeExecutionTarget();
    void Adapter_ContextAction_IsMeleeExecutionAttacker();
    void Adapter_ContextAction_IsMeleeExecution();
    void Adapter_ContextAction_IsLeeching();
    void Adapter_ContextAction_IsBusy();
    void Adapter_ContextAction_IsActive();
    void Adapter_IsSwitching();
    void Adapter_ClearOffhand();
    void Adapter_IsUsingOffhandWeapon();
    void Adapter_GetWeaponDisableFlags();
    void Adapter_IsWeaponSlotDisabled();
    void Adapter_GetSelectedWeapon();
    void Adapter_SetSelectedOffhand();
    void Adapter_GetNormalWeapon();
    void Adapter_GetOffhandWeapon();
    void Adapter_GetLatestPrimaryWeaponForIndexZeroOrOne();
    void Adapter_GetLatestPrimaryWeapon();
    void Adapter_GetSidearmWeapon();
    void Adapter_GetAntiTitanWeapon();
    void Adapter_GetActiveWeapon();
}

static __forceinline ScriptFuncBinding& ScriptMem_Alloc(ScriptFuncVec& vec)
{
    return vec.m_pMemory[ServerScriptBinding::ScriptFuncVec_AddToTail(&vec)];
}

// @decomp va=0x140605de0 symbol=Script_RegisterClientCombatCharacterClassFuncs status=cleaned name=Script_RegisterClientCombatCharacterClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientCombatCharacterClassFuncs()
{
    if (g_ClientCombatCharacterRegistered_16A292838)
        return;

    g_ClientCombatCharacterRegistered_16A292838 = true;
    g_ClientCombatCharacterClassDesc_1422B4510.m_pszDescription = "Base Combat Characters (client-side)";
    g_ClientCombatCharacterClassDesc_1422B4510.m_pszScriptName = "C_BaseCombatCharacter";
    g_ClientCombatCharacterClassDesc_1422B4510.m_pszClassName = "C_BaseCombatCharacter";
    g_ClientCombatCharacterClassDesc_1422B4510.m_pBaseClass = &g_ClientAnimatingClassDesc_141F2E810;
    g_ClientCombatCharacterClassDesc_1422B4510.m_pNext = nullptr;

    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetActiveWeapon";
        b.m_pszFunction = "Script_GetActiveWeapon";
        b.m_pszDescription = "Returns the active weapon.";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetActiveWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetActiveWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_ManualFunctions);
        b.m_pszDescription = "Returns all active weapons. Array indices will not match active weapon slot values and the array will have no null elements.";
        b.m_pszScriptName = "GetAllActiveWeapons";
        b.m_pszFunction = "Script_GetAllActiveWeapons";
        b.m_pAdapter = (void*)&Adapter_GetAllActiveWeapons;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns the anti titan weapon.";
        b.m_pszScriptName = "GetAntiTitanWeapon";
        b.m_pszFunction = "Script_GetAntiTitanWeapon";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_GetAntiTitanWeapon;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetSidearmWeapon";
        b.m_pszFunction = "Script_GetSidearmWeapon";
        b.m_pAdapter = (void*)&Adapter_GetSidearmWeapon;
        b.m_pszDescription = "Returns the active weapon.";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns the last primary weapon used";
        b.m_pszScriptName = "GetLatestPrimaryWeapon";
        b.m_pszFunction = "Script_GetLatestPrimaryWeapon";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetLatestPrimaryWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetLatestPrimaryWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetLatestPrimaryWeaponForIndexZeroOrOne";
        b.m_pszFunction = "Script_GetLatestPrimaryWeaponForIndexZeroOrOne";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetLatestPrimaryWeaponForIndexZeroOrOne;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetLatestPrimaryWeaponForIndexZeroOrOne;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_ManualFunctions);
        b.m_pszDescription = "Get array of the main weapons.";
        b.m_pszScriptName = "GetMainWeapons";
        b.m_pszFunction = "Script_Weapon_GetMainArray";
        b.m_pAdapter = (void*)&Adapter_GetMainWeapons;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Get the offhand weapon in the specified slot.";
        b.m_pszScriptName = "GetOffhandWeapon";
        b.m_pszFunction = "Script_Weapon_GetOffhand";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetOffhandWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetOffhandWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Get the normal weapon in the specified slot.";
        b.m_pszScriptName = "GetNormalWeapon";
        b.m_pszFunction = "Script_Weapon_GetNormal";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetNormalWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetNormalWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Set the selected offhand weapon.";
        b.m_pszScriptName = "SetSelectedOffhand";
        b.m_pszFunction = "Script_Weapon_SetSelectedOffhand";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSelectedOffhand;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699960(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSelectedOffhand;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_ManualFunctions);
        b.m_pszDescription = "Get array of the offhand weapons.";
        b.m_pszScriptName = "GetOffhandWeapons";
        b.m_pszFunction = "Script_Weapon_GetOffhandArray";
        b.m_pAdapter = (void*)&Adapter_GetOffhandWeapons;
        b.m_pszReturnType = "array< entity >";
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns the selected weapon.";
        b.m_pszScriptName = "GetSelectedWeapon";
        b.m_pszFunction = "Script_GetSelectedWeapon";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetSelectedWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699850(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetSelectedWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns true if the weapon slot is disabled";
        b.m_pszScriptName = "IsWeaponSlotDisabled";
        b.m_pszFunction = "Script_Weapon_IsSlotDisabled";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_IsWeaponSlotDisabled;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_IsWeaponSlotDisabled;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns the weapon disable flags that are active";
        b.m_pszScriptName = "GetWeaponDisableFlags";
        b.m_pszFunction = "Script_Weapon_GetDisableFlags";
        b.m_pAdapter = (void*)&Adapter_GetWeaponDisableFlags;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns true if player is using an offhand weapon in the active slot.";
        b.m_pszScriptName = "IsUsingOffhandWeapon";
        b.m_pszFunction = "Script_Weapon_IsUsingOffhand";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_IsUsingOffhandWeapon;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_IsUsingOffhandWeapon;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Clear the player's offhand ability";
        b.m_pszScriptName = "ClearOffhand";
        b.m_pszFunction = "Script_Weapon_ClearOffhand";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_ClearOffhand;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_ClearOffhand;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns true if the player is switching weapons in the specified slot.";
        b.m_pszScriptName = "IsSwitching";
        b.m_pszFunction = "Script_Weapon_IsSwitching";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_IsSwitching;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_IsSwitching;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of any context action (like melee or leeching)";
        b.m_pszScriptName = "ContextAction_IsActive";
        b.m_pszFunction = "ContextAction_IsActive";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsActive;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of a busy context action";
        b.m_pszScriptName = "ContextAction_IsBusy";
        b.m_pszFunction = "ContextAction_IsBusy";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsBusy;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether in the middle of a leeching context action";
        b.m_pszScriptName = "ContextAction_IsLeeching";
        b.m_pszFunction = "ContextAction_IsLeeching";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsLeeching;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns true if the entity is in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecution";
        b.m_pszFunction = "ContextAction_IsMeleeExecution";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsMeleeExecution;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns true if the entity is an attacker in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecutionAttacker";
        b.m_pszFunction = "ContextAction_IsMeleeExecutionAttacker";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsMeleeExecutionAttacker;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_nParamTypesAddress = 0;
        b.m_pszDescription = "Returns true if the entity is a target in the middle of a melee execution context action";
        b.m_pszScriptName = "ContextAction_IsMeleeExecutionTarget";
        b.m_pszFunction = "ContextAction_IsMeleeExecutionTarget";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsMeleeExecutionTarget;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether entity is in the middle of a battery requisition context action";
        b.m_pszScriptName = "ContextAction_IsRequisitionBattery";
        b.m_pszFunction = "ContextAction_IsRequisitionBattery";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsRequisitionBattery;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a rodeo context action";
        b.m_pszScriptName = "ContextAction_IsRodeo";
        b.m_pszFunction = "ContextAction_IsRodeo";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsRodeo;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a vehicle context action";
        b.m_pszScriptName = "ContextAction_IsInVehicle";
        b.m_pszFunction = "ContextAction_IsInVehicle";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsInVehicle;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a zipline context action";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszScriptName = "ContextAction_IsZipline";
        b.m_pszFunction = "ContextAction_IsZipline";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsZipline;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a fastball context action";
        b.m_pszScriptName = "ContextAction_IsFastball";
        b.m_pszFunction = "ContextAction_IsFastball";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsFastball;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a revive context action";
        b.m_pszScriptName = "ContextAction_IsReviving";
        b.m_pszFunction = "ContextAction_IsReviving";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsReviving;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns whether the player is in a being-revived context action";
        b.m_pszScriptName = "ContextAction_IsBeingRevived";
        b.m_pszFunction = "ContextAction_IsBeingRevived";
        b.m_pAdapter = (void*)&Adapter_ContextAction_IsBeingRevived;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as in the middle of a busy context action (so other things don't interrupt them)";
        b.m_pszScriptName = "ContextAction_SetBusy";
        b.m_pszFunction = "ContextAction_SetBusy";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_ContextAction_SetBusy;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer doing some kind of context action";
        b.m_pszScriptName = "ContextAction_ClearBusy";
        b.m_pszFunction = "ContextAction_ClearBusy";
        b.m_pAdapter = (void*)&Adapter_ContextAction_ClearBusy;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as inside a vehicle";
        b.m_pszScriptName = "ContextAction_SetInVehicle";
        b.m_pszFunction = "ContextAction_SetInVehicle";
        b.m_pAdapter = (void*)&Adapter_ContextAction_SetInVehicle;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer inside a vehicle";
        b.m_pszScriptName = "ContextAction_ClearInVehicle";
        b.m_pszFunction = "ContextAction_ClearInVehicle";
        b.m_pAdapter = (void*)&Adapter_ContextAction_ClearInVehicle;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity is executing a fastball";
        b.m_pszScriptName = "ContextAction_SetFastball";
        b.m_pszFunction = "ContextAction_SetFastball";
        b.m_pAdapter = (void*)&Adapter_ContextAction_SetFastball;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer executing a fastball";
        b.m_pszScriptName = "ContextAction_ClearFastball";
        b.m_pszFunction = "ContextAction_ClearFastball";
        b.m_pAdapter = (void*)&Adapter_ContextAction_ClearFastball;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as executing a revive";
        b.m_pszScriptName = "ContextAction_SetReviving";
        b.m_pszFunction = "ContextAction_SetReviving";
        b.m_pAdapter = (void*)&Adapter_ContextAction_SetReviving;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer executing a revive";
        b.m_pszScriptName = "ContextAction_ClearReviving";
        b.m_pszFunction = "ContextAction_ClearReviving";
        b.m_pAdapter = (void*)&Adapter_ContextAction_ClearReviving;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as being revived";
        b.m_pszScriptName = "ContextAction_SetBeingRevived";
        b.m_pszFunction = "ContextAction_SetBeingRevived";
        b.m_pAdapter = (void*)&Adapter_ContextAction_SetBeingRevived;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Marks the entity as no longer being revived";
        b.m_pszScriptName = "ContextAction_ClearBeingRevived";
        b.m_pszFunction = "ContextAction_ClearBeingRevived";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pAdapter = (void*)&Adapter_ContextAction_ClearBeingRevived;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns position that has been offset relative to the view";
        b.m_pszScriptName = "OffsetPositionFromView";
        b.m_pszFunction = "OffsetPositionFromView_Script";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_OffsetPositionFromView;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699a50(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_OffsetPositionFromView;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns angles that has been offset relative to the view";
        b.m_pszScriptName = "OffsetFromViewAngles";
        b.m_pszFunction = "OffsetFromViewAngles_Script";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_OffsetFromViewAngles;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699af0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_OffsetFromViewAngles;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Get the amount of currently loaded ammo in the active weapon.";
        b.m_pszScriptName = "GetActiveWeaponPrimaryAmmoLoaded";
        b.m_pszFunction = "Script_GetActiveWeaponPrimaryAmmoLoaded";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_GetActiveWeaponPrimaryAmmoLoaded;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698d50(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_GetActiveWeaponPrimaryAmmoLoaded;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Get deferred trace fraction from eye to local player eye";
        b.m_pszScriptName = "TraceToLocalPlayerSimple";
        b.m_pszFunction = "Script_TraceToLocalPlayerSimple";
        b.m_pAdapter = (void*)&Adapter_TraceToLocalPlayerSimple;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_ManualFunctions);
        b.m_pszDescription = "Get deferred trace result from eye to local player eye, return NULL if deferred trace is not available";
        b.m_pszReturnType = "TraceResults ornull";
        b.m_pszScriptName = "TraceToLocalPlayer";
        b.m_pszFunction = "Script_TraceToLocalPlayer";
        b.m_pAdapter = (void*)&Adapter_TraceToLocalPlayer;
        b.m_pszArgTypes = "";
        b.m_b28 = 0;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has started (for the attacker)";
        b.m_pszScriptName = "PlayerMelee_ExecutionStartAttacker";
        b.m_pszFunction = "PlayerMelee_ExecutionStartAttacker";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_PlayerMelee_ExecutionStartAttacker;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699bb0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_PlayerMelee_ExecutionStartAttacker;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has started (for the target/victim)";
        b.m_pszScriptName = "PlayerMelee_ExecutionStartTarget";
        b.m_pszFunction = "PlayerMelee_ExecutionStartTarget";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_PlayerMelee_ExecutionStartTarget;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140699c20(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_PlayerMelee_ExecutionStartTarget;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has ended (for the attacker)";
        b.m_pszScriptName = "PlayerMelee_ExecutionEndAttacker";
        b.m_pszFunction = "PlayerMelee_ExecutionEndAttacker";
        b.m_pAdapter = (void*)&Adapter_PlayerMelee_ExecutionEndAttacker;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Let script tell code a melee attack has ended (for the target/victim)";
        b.m_pszScriptName = "PlayerMelee_ExecutionEndTarget";
        b.m_pszFunction = "PlayerMelee_ExecutionEndTarget";
        b.m_pAdapter = (void*)&Adapter_PlayerMelee_ExecutionEndTarget;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Gets the titanSoul for this entity";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_pszScriptName = "GetTitanSoul";
        b.m_pszFunction = "Script_GetTitanSoul";
        b.m_pAdapter = (void*)&Adapter_GetTitanSoul;
        b.m_nFlags = 0;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "IsPhaseShiftedOrPending";
        b.m_pszFunction = "Script_IsPhaseShiftedOrPending";
        b.m_pAdapter = (void*)&Adapter_IsPhaseShiftedOrPending;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "PhaseShiftBegin";
        b.m_pszFunction = "Script_PhaseShiftBegin";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_PhaseShiftBegin;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_1406995a0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_PhaseShiftBegin;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "EnablePhaseShiftFlags";
        b.m_pszFunction = "Script_EnablePhaseShiftFlags";
        b.m_pAdapter = (void*)&Adapter_EnablePhaseShiftFlags;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "";
        b.m_pszScriptName = "DisablePhaseShiftFlags";
        b.m_pszFunction = "Script_DisablePhaseShiftFlags";
        b.m_pAdapter = (void*)&Adapter_DisablePhaseShiftFlags;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "PhaseShiftCancel";
        b.m_pszFunction = "Script_PhaseShiftCancel";
        b.m_pAdapter = (void*)&Adapter_PhaseShiftCancel;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Time left in phase shift.";
        b.m_pszScriptName = "PhaseShiftTimeRemaining";
        b.m_pszFunction = "Script_PhaseShiftTimeRemaining";
        b.m_pAdapter = (void*)&Adapter_PhaseShiftTimeRemaining;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "PhaseShiftTimePassed";
        b.m_pszFunction = "PhaseShiftTimePassed";
        b.m_pAdapter = (void*)&Adapter_PhaseShiftTimePassed;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Gets the entity you are about to phase shift into";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_pszScriptName = "GetEntityAtPhaseShiftExitPosition";
        b.m_pszFunction = "Script_GetEntityAtPhaseShiftExitPosition";
        b.m_pAdapter = (void*)&Adapter_GetEntityAtPhaseShiftExitPosition;
        b.m_nReturnType = 13;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Gets the view vector of a player or NPC. Prefer GetViewVector or GetNPCViewVector when you know whether you're working with a player or NPC.";
        b.m_pszScriptName = "GetPlayerOrNPCViewVector";
        b.m_pszFunction = "ScriptGetPlayerOrNPCViewVector";
        b.m_pAdapter = (void*)&Adapter_GetPlayerOrNPCViewVector;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 3;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "Returns the last time the entity fired a bullet weapon.";
        b.m_pszScriptName = "GetLastFiredTime";
        b.m_pszFunction = "GetLastFiredTime";
        b.m_pAdapter = (void*)&Adapter_GetLastFiredTime;
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "AddSharedEnergy";
        b.m_pszFunction = "Script_AddSharedEnergy";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_AddSharedEnergy;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_AddSharedEnergy;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "TakeSharedEnergy";
        b.m_pszFunction = "Script_TakeSharedEnergy";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_TakeSharedEnergy;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_TakeSharedEnergy;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "CanUseSharedEnergy";
        b.m_pszFunction = "Script_CanUseSharedEnergy";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_CanUseSharedEnergy;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698220(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_CanUseSharedEnergy;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyCount";
        b.m_pszFunction = "Script_GetSharedEnergyCount";
        b.m_pAdapter = (void*)&Adapter_GetSharedEnergyCount;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "";
        b.m_pszScriptName = "SetSharedEnergyTotal";
        b.m_pszFunction = "Script_SetSharedEnergyTotal";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSharedEnergyTotal;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSharedEnergyTotal;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyTotal";
        b.m_pszFunction = "Script_GetSharedEnergyTotal";
        b.m_pAdapter = (void*)&Adapter_GetSharedEnergyTotal;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "SetSharedEnergyRegenRate";
        b.m_pszFunction = "Script_SetSharedEnergyRegenRate";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSharedEnergyRegenRate;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSharedEnergyRegenRate;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszScriptName = "GetSharedEnergyRegenRate";
        b.m_pszFunction = "Script_GetSharedEnergyRegenRate";
        b.m_pAdapter = (void*)&Adapter_GetSharedEnergyRegenRate;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "SetSharedEnergyRegenDelay";
        b.m_pszFunction = "Script_SetSharedEnergyRegenDelay";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSharedEnergyRegenDelay;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSharedEnergyRegenDelay;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszScriptName = "GetSharedEnergyRegenDelay";
        b.m_pszFunction = "Script_GetSharedEnergyRegenDelay";
        b.m_pAdapter = (void*)&Adapter_GetSharedEnergyRegenDelay;
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 1;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszArgTypes = "float duration";
        b.m_pszScriptName = "SetSharedEnergyPenaltyDuration";
        b.m_pszFunction = "Script_SetSharedEnergyPenaltyDuration";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSharedEnergyPenaltyDuration;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_1406993d0(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSharedEnergyPenaltyDuration;
    }
    {
        ScriptFuncBinding& b = ScriptMem_Alloc(g_ClientCombatCharacterClassDesc_1422B4510.m_Functions);
        b.m_pszArgTypes = "int threshold";
        b.m_pszScriptName = "SetSharedEnergyLockoutThreshold";
        b.m_pszFunction = "Script_SetSharedEnergyLockoutThreshold";
        b.m_pszDescription = "";
        b.m_nParamTypesAddress = 0;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = "void";
        b.m_nFlags = 0;
        MemFnPtr mfn;
        mfn.m_pFn = (void*)&MemberFn_SetSharedEnergyLockoutThreshold;
        mfn.m_nAdj = 0;
        mfn.m_nVtblOffset = 0;
        ScriptBinding_Deduce_140698290(&b, 0, mfn);
        b.m_pAdapter = (void*)&Adapter_SetSharedEnergyLockoutThreshold;
    }
}
