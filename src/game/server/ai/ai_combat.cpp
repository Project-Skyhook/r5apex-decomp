#include "vscript/script_receiver.h"

namespace
{
using namespace ScriptBinding;

extern "C" {
void Ai_Set_140e9a880(void* pEnt);
void Ai_Set_140e9a810(void* pEnt);
void AI_UpdateAnimationLayers_140EB9C10(void* pEnt);
void Unfreeze_140EB6F30(void* pEnt);
void AI_MethodVoid_140EB6E50(void* pEnt);
void Net_Set_140ec03f0(void* pEnt);
void Net_Set_140ec03b0(void* pEnt);
void CAI_BaseNPC_UpdateSquad5CD0_B5(void* pEnt);
void CAI_EnemiesUpdateC(void* pEnt);
void CAI_InvalidateLastKnownPos(void* pEnt);
void AI_ResetMatchingTarget_140EC0FD0(void* pEnt);
void Ai_Set_140ec0180(void* pEnt);
void Ai_Set_140ec0100(void* pEnt);
void CAI_ClearGoalStateIf2(void* pEnt);
void CAI_BaseNPC_ResetRouteGoal_B8(void* pEnt);
void CAI_BaseNPC_EnsureIdleActivity_B6(void* pEnt);
void CAI_BaseNPC_ResetSubTimer1C_B5(void* pEnt);
void Ai_Set_140edd520(void* pEnt);
void ResetGroundCheck_140E902B0(void* pEnt);
void CAI_SquadClearFlag2(void* pEnt);
void CAI_SquadSetFlag2(void* pEnt);
void CAI_SquadEnableAndSetTime(void* pEnt);
void AI_BehaviorField_ebe100(void* pEnt);
void ClearFireteam_140EBCD60(void* pEnt);
void CAI_SetEnemyDistMax(void* pEnt, f32 flVal);
void CAI_SetEnemyDistMin(void* pEnt, f32 flVal);
void SetFloatField_140EC0430(void* pEnt, f32 flVal);
void SetFloatField_140E81390(void* pEnt, f32 flVal);
void CAI_BaseNPC_SetMotorFloatC4_B5(void* pEnt, f32 flVal);
void ExtendDeadline_140E99940(void* pEnt, f32 flVal);
void CAI_SetNavParam28(void* pEnt, f32 flVal);
void CAI_SetProfileFloat1C(void* pEnt, f32 flVal);
void SetFloatField_140EA2B50(void* pEnt, f32 flVal);
void AI_SetArrivalTolerance_140EBE2A0(void* pEnt, f32 flVal);
void SetAssaultTolerance_140EBE230(void* pEnt, f32 flVal);
void SetAssaultRadius_140EBE1A0(void* pEnt, f32 flVal);
void AI_BehaviorField_ebe360(void* pEnt, f32 flVal);
void AI_BehaviorField_ebd290(void* pEnt, f32 flVal);
void AI_BehaviorField_ebd230(void* pEnt, f32 flVal);
void AI_BehaviorField_ebd1d0(void* pEnt, f32 flVal);
void CAI_SetTimer5C58(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlagBit2_B5(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlagBit800_B5(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlagBit0Inv_B5(void* pEnt, bool bVal);
void Ai_Set_140e81600(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlagBit400_B5(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlagBit200_B5(void* pEnt, bool bVal);
void AI_ToggleState_140EC02E0(void* pEnt, bool bVal);
void CAI_SetInvertedFlag5A88(void* pEnt, bool bVal);
void SetNPCNavigationState(void* pEnt, bool bVal);
void Ai_Set_140ec02d0(void* pEnt, bool bVal);
void CAI_BaseNPC_SetFlag5BFC_Bit7_B4(void* pEnt, bool bVal);
void CAI_SetNavFlags6000(void* pEnt, bool bVal);
void AI_BehaviorField_ebe440(void* pEnt, bool bVal);
void SetScriptBounds_140EBA430(void* pEnt, bool bVal);
void AI_RemoveActivityLayer_140EB9B60(void* pEnt, const char* pszStr);
void CAI_StartScriptedSequence(void* pEnt, const char* pszStr);
void RequestSchedule_140EC11D0(void* pEnt, const char* pszStr);
void AI_SetHullTypeByName(void* pEnt, const char* pszStr);
void SetScriptDeathActivity_140EC0110(void* pEnt, const char* pszStr);
void SetScriptAttackSequence_140EC00A0(void* pEnt, const char* pszStr);
void CAI_BaseNPC_SetEyeAttachment_B15(void* pEnt, const char* pszStr);
void AI_SetMoveAnim_140EBFF40(void* pEnt, const char* pszStr);
void CAI_SetSquadName_AT(void* pEnt, const char* pszStr);
void AI_SetAssaultCallback_140EBDF10(void* pEnt, const char* pszStr);
void CAI_BaseNPC_ActivateBehaviorByName_B15(void* pEnt, const char* pszStr);
void EnableBehavior_140EBCE70(void* pEnt, const char* pszStr);
void SetBehaviorSelector_140E98090(void* pEnt, const char* pszStr);
void CAI_SetScriptBehavior(void* pEnt, const char* pszStr);
}

template<class Method>
static FORCEINLINE int CallBool(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    method(pEnt, v->args[1].integer != 0);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallStr(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    method(pEnt, v->args[1].stringObject + 0x40);
    return Finish(v, 0);
}
}

// @decomp va=0x140f388d0 symbol=SQBind_AI_140f388d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f388d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f388d0(VM* v)
{
    return CallReceiver(v, Ai_Set_140e9a880);
}

// @decomp va=0x140f38a40 symbol=SQBind_AI_140f38a40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38a40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38a40(VM* v)
{
    return CallReceiver(v, Ai_Set_140e9a810);
}

// @decomp va=0x140f38ee0 symbol=SQBind_AI_140f38ee0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38ee0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38ee0(VM* v)
{
    return CallReceiver(v, AI_UpdateAnimationLayers_140EB9C10);
}

// @decomp va=0x140f3a4e0 symbol=SQBind_AI_140f3a4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a4e0(VM* v)
{
    return CallReceiver(v, Unfreeze_140EB6F30);
}

// @decomp va=0x140f3a530 symbol=SQBind_AI_140f3a530 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a530 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a530(VM* v)
{
    return CallReceiver(v, AI_MethodVoid_140EB6E50);
}

// @decomp va=0x140f3a580 symbol=SQBind_AI_140f3a580 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a580 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a580(VM* v)
{
    return CallReceiver(v, Net_Set_140ec03f0);
}

// @decomp va=0x140f3a5d0 symbol=SQBind_AI_140f3a5d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a5d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a5d0(VM* v)
{
    return CallReceiver(v, Net_Set_140ec03b0);
}

// @decomp va=0x140f3aa70 symbol=SQBind_AI_140f3aa70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aa70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aa70(VM* v)
{
    return CallReceiver(v, CAI_BaseNPC_UpdateSquad5CD0_B5);
}

// @decomp va=0x140f3aac0 symbol=SQBind_AI_140f3aac0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aac0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aac0(VM* v)
{
    return CallReceiver(v, CAI_EnemiesUpdateC);
}

// @decomp va=0x140f3ab90 symbol=SQBind_AI_140f3ab90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ab90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ab90(VM* v)
{
    return CallReceiver(v, CAI_InvalidateLastKnownPos);
}

// @decomp va=0x140f3aca0 symbol=SQBind_AI_140f3aca0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aca0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aca0(VM* v)
{
    return CallReceiver(v, AI_ResetMatchingTarget_140EC0FD0);
}

// @decomp va=0x140f3b000 symbol=SQBind_AI_140f3b000 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b000(VM* v)
{
    return CallReceiver(v, Ai_Set_140ec0180);
}

// @decomp va=0x140f3b0b0 symbol=SQBind_AI_140f3b0b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b0b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b0b0(VM* v)
{
    return CallReceiver(v, Ai_Set_140ec0100);
}

// @decomp va=0x140f3b160 symbol=SQBind_AI_140f3b160 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b160 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b160(VM* v)
{
    return CallReceiver(v, CAI_ClearGoalStateIf2);
}

// @decomp va=0x140f3b210 symbol=SQBind_AI_140f3b210 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b210 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b210(VM* v)
{
    return CallReceiver(v, CAI_BaseNPC_ResetRouteGoal_B8);
}

// @decomp va=0x140f3b490 symbol=SQBind_AI_140f3b490 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b490 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b490(VM* v)
{
    return CallReceiver(v, CAI_BaseNPC_EnsureIdleActivity_B6);
}

// @decomp va=0x140f3b7e0 symbol=SQBind_AI_140f3b7e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b7e0(VM* v)
{
    return CallReceiver(v, CAI_BaseNPC_ResetSubTimer1C_B5);
}

// @decomp va=0x140f3c300 symbol=SQBind_AI_140f3c300 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c300 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c300(VM* v)
{
    return CallReceiver(v, Ai_Set_140edd520);
}

// @decomp va=0x140f3c7e0 symbol=SQBind_AI_140f3c7e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c7e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c7e0(VM* v)
{
    return CallReceiver(v, ResetGroundCheck_140E902B0);
}

// @decomp va=0x140f3c970 symbol=SQBind_AI_140f3c970 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c970 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c970(VM* v)
{
    return CallReceiver(v, CAI_SquadClearFlag2);
}

// @decomp va=0x140f3c9c0 symbol=SQBind_AI_140f3c9c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c9c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c9c0(VM* v)
{
    return CallReceiver(v, CAI_SquadSetFlag2);
}

// @decomp va=0x140f3ca10 symbol=SQBind_AI_140f3ca10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ca10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ca10(VM* v)
{
    return CallReceiver(v, CAI_SquadEnableAndSetTime);
}

// @decomp va=0x140f3cce0 symbol=SQBind_AI_140f3cce0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cce0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cce0(VM* v)
{
    return CallReceiver(v, AI_BehaviorField_ebe100);
}

// @decomp va=0x140f3d540 symbol=SQBind_AI_140f3d540 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d540 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d540(VM* v)
{
    return CallReceiver(v, ClearFireteam_140EBCD60);
}

// @decomp va=0x140f38920 symbol=SQBind_AI_140f38920 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38920 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38920(VM* v)
{
    return CallReceiverFloat(v, CAI_SetEnemyDistMax);
}

// @decomp va=0x140f38a90 symbol=SQBind_AI_140f38a90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38a90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38a90(VM* v)
{
    return CallReceiverFloat(v, CAI_SetEnemyDistMin);
}

// @decomp va=0x140f39a10 symbol=SQBind_AI_140f39a10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39a10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39a10(VM* v)
{
    return CallReceiverFloat(v, SetFloatField_140EC0430);
}

// @decomp va=0x140f39b40 symbol=SQBind_AI_140f39b40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39b40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39b40(VM* v)
{
    return CallReceiverFloat(v, SetFloatField_140E81390);
}

// @decomp va=0x140f39bb0 symbol=SQBind_AI_140f39bb0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39bb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39bb0(VM* v)
{
    return CallReceiverFloat(v, CAI_BaseNPC_SetMotorFloatC4_B5);
}

// @decomp va=0x140f39c20 symbol=SQBind_AI_140f39c20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39c20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39c20(VM* v)
{
    return CallReceiverFloat(v, ExtendDeadline_140E99940);
}

// @decomp va=0x140f3b5a0 symbol=SQBind_AI_140f3b5a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b5a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b5a0(VM* v)
{
    return CallReceiverFloat(v, CAI_SetNavParam28);
}

// @decomp va=0x140f3b8e0 symbol=SQBind_AI_140f3b8e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b8e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b8e0(VM* v)
{
    return CallReceiverFloat(v, CAI_SetProfileFloat1C);
}

// @decomp va=0x140f3bac0 symbol=SQBind_AI_140f3bac0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bac0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bac0(VM* v)
{
    return CallReceiverFloat(v, SetFloatField_140EA2B50);
}

// @decomp va=0x140f3cb20 symbol=SQBind_AI_140f3cb20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cb20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cb20(VM* v)
{
    return CallReceiverFloat(v, AI_SetArrivalTolerance_140EBE2A0);
}

// @decomp va=0x140f3cb90 symbol=SQBind_AI_140f3cb90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cb90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cb90(VM* v)
{
    return CallReceiverFloat(v, SetAssaultTolerance_140EBE230);
}

// @decomp va=0x140f3cc00 symbol=SQBind_AI_140f3cc00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cc00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cc00(VM* v)
{
    return CallReceiverFloat(v, SetAssaultRadius_140EBE1A0);
}

// @decomp va=0x140f3cc70 symbol=SQBind_AI_140f3cc70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3cc70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3cc70(VM* v)
{
    return CallReceiverFloat(v, AI_BehaviorField_ebe360);
}

// @decomp va=0x140f3d2a0 symbol=SQBind_AI_140f3d2a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d2a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d2a0(VM* v)
{
    return CallReceiverFloat(v, AI_BehaviorField_ebd290);
}

// @decomp va=0x140f3d310 symbol=SQBind_AI_140f3d310 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d310 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d310(VM* v)
{
    return CallReceiverFloat(v, AI_BehaviorField_ebd230);
}

// @decomp va=0x140f3d380 symbol=SQBind_AI_140f3d380 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d380 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d380(VM* v)
{
    return CallReceiverFloat(v, AI_BehaviorField_ebd1d0);
}

// @decomp va=0x140f38e80 symbol=SQBind_AI_140f38e80 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38e80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38e80(VM* v)
{
    return CallBool(v, CAI_SetTimer5C58);
}

// @decomp va=0x140f39cf0 symbol=SQBind_AI_140f39cf0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39cf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39cf0(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlagBit2_B5);
}

// @decomp va=0x140f39e70 symbol=SQBind_AI_140f39e70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39e70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39e70(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlagBit800_B5);
}

// @decomp va=0x140f39ed0 symbol=SQBind_AI_140f39ed0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ed0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ed0(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlagBit0Inv_B5);
}

// @decomp va=0x140f39f90 symbol=SQBind_AI_140f39f90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39f90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39f90(VM* v)
{
    return CallBool(v, Ai_Set_140e81600);
}

// @decomp va=0x140f3a620 symbol=SQBind_AI_140f3a620 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a620 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a620(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlagBit400_B5);
}

// @decomp va=0x140f3a680 symbol=SQBind_AI_140f3a680 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a680 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a680(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlagBit200_B5);
}

// @decomp va=0x140f3a6e0 symbol=SQBind_AI_140f3a6e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a6e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a6e0(VM* v)
{
    return CallBool(v, AI_ToggleState_140EC02E0);
}

// @decomp va=0x140f3a740 symbol=SQBind_AI_140f3a740 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a740 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a740(VM* v)
{
    return CallBool(v, CAI_SetInvertedFlag5A88);
}

// @decomp va=0x140f3a7a0 symbol=SQBind_AI_140f3a7a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a7a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a7a0(VM* v)
{
    return CallBool(v, SetNPCNavigationState);
}

// @decomp va=0x140f3af40 symbol=SQBind_AI_140f3af40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3af40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3af40(VM* v)
{
    return CallBool(v, Ai_Set_140ec02d0);
}

// @decomp va=0x140f3afa0 symbol=SQBind_AI_140f3afa0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3afa0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3afa0(VM* v)
{
    return CallBool(v, CAI_BaseNPC_SetFlag5BFC_Bit7_B4);
}

// @decomp va=0x140f3b4e0 symbol=SQBind_AI_140f3b4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b4e0(VM* v)
{
    return CallBool(v, CAI_SetNavFlags6000);
}

// @decomp va=0x140f3ca60 symbol=SQBind_AI_140f3ca60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ca60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ca60(VM* v)
{
    return CallBool(v, AI_BehaviorField_ebe440);
}

// @decomp va=0x140f3d740 symbol=SQBind_AI_140f3d740 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d740 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d740(VM* v)
{
    return CallBool(v, SetScriptBounds_140EBA430);
}

// @decomp va=0x140f38f30 symbol=SQBind_AI_140f38f30 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38f30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38f30(VM* v)
{
    return CallStr(v, AI_RemoveActivityLayer_140EB9B60);
}

// @decomp va=0x140f39270 symbol=SQBind_AI_140f39270 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39270 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39270(VM* v)
{
    return CallStr(v, CAI_StartScriptedSequence);
}

// @decomp va=0x140f3a800 symbol=SQBind_AI_140f3a800 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a800 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a800(VM* v)
{
    return CallStr(v, RequestSchedule_140EC11D0);
}

// @decomp va=0x140f3ae70 symbol=SQBind_AI_140f3ae70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ae70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ae70(VM* v)
{
    return CallStr(v, AI_SetHullTypeByName);
}

// @decomp va=0x140f3b050 symbol=SQBind_AI_140f3b050 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b050 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b050(VM* v)
{
    return CallStr(v, SetScriptDeathActivity_140EC0110);
}

// @decomp va=0x140f3b100 symbol=SQBind_AI_140f3b100 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b100 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b100(VM* v)
{
    return CallStr(v, SetScriptAttackSequence_140EC00A0);
}

// @decomp va=0x140f3b1b0 symbol=SQBind_AI_140f3b1b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b1b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b1b0(VM* v)
{
    return CallStr(v, CAI_BaseNPC_SetEyeAttachment_B15);
}

// @decomp va=0x140f3b260 symbol=SQBind_AI_140f3b260 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b260 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b260(VM* v)
{
    return CallStr(v, AI_SetMoveAnim_140EBFF40);
}

// @decomp va=0x140f3c350 symbol=SQBind_AI_140f3c350 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c350 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c350(VM* v)
{
    return CallStr(v, CAI_SetSquadName_AT);
}

// @decomp va=0x140f3d0c0 symbol=SQBind_AI_140f3d0c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d0c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d0c0(VM* v)
{
    return CallStr(v, AI_SetAssaultCallback_140EBDF10);
}

// @decomp va=0x140f3d480 symbol=SQBind_AI_140f3d480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d480(VM* v)
{
    return CallStr(v, CAI_BaseNPC_ActivateBehaviorByName_B15);
}

// @decomp va=0x140f3d4e0 symbol=SQBind_AI_140f3d4e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d4e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d4e0(VM* v)
{
    return CallStr(v, EnableBehavior_140EBCE70);
}

// @decomp va=0x140f3daf0 symbol=SQBind_AI_140f3daf0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3daf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3daf0(VM* v)
{
    return CallStr(v, SetBehaviorSelector_140E98090);
}

// @decomp va=0x140f3dbe0 symbol=SQBind_AI_140f3dbe0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3dbe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3dbe0(VM* v)
{
    return CallStr(v, CAI_SetScriptBehavior);
}
