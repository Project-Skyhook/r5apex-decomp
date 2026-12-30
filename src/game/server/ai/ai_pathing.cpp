#include "vscript/script_receiver.h"

namespace
{
using namespace ScriptBinding;

extern "C" {
bool CAI_GetSettingsField18E4(void* pEnt);
bool Ai_Check_140ea3d20(void* pEnt);
bool CanUseNavigationTransition(void* pEnt);
bool CAI_BaseNPC_CanRunSpecialSched_B5(void* pEnt);
bool Ai_ReadBits_140e8e2d0(void* pEnt);
bool Ent_CheckGlobalFlagW12B(void* pEnt);
bool CBaseEntity_CheckStateFlag_140B3D8D0(void* pEnt);
bool CWeapon_GetInfoFlagA09(void* pEnt);
bool Ai_Read_140e81610(void* pEnt);
bool Ai_Read_140e815d0(void* pEnt);
bool CAI_BaseNPC_HasFlag6000_B5(void* pEnt);
bool Ai_Read_140e815c0(void* pEnt);
bool Ai_Check_140e81380(void* pEnt);
void* CAI_GetSettingsField1870(void* pEnt);
void SQ_PushHandle_1405A8FB0(VM* v, void* value);
void* CAI_BaseNPC_GetHintEnemy_B5(void* pEnt);
void SQVM_PushEntObjNullGS(VM* v, void* value);
void* Server_ResolveHandle_140ebfbf0(void* pEnt);
void* Server_ResolveHandle_140e81590(void* pEnt);
void* Server_ResolveHandle_140ebf6e0(void* pEnt);
void* AI_NearestCandidate_140EBF470(void* pEnt);
void* AI_GetSecondaryLinkedEntity(void* pEnt);
void* AI_GetPrimaryLinkedEntity(void* pEnt);
void* GetVector_140F43434(void* pEnt);
void sq_pushvector_141061D30(VM* v, void* value);
void* GetVector_140F4341C(void* pEnt);
void* Interface_Forward_140EBF3E0(void* pEnt);
void* GetFollowTarget_140EBD2F0(void* pEnt);
void CAI_BaseNPC_SetNavFlags_B5(void* pEnt, s32 nVal);
void Ai_Set_140ec01f0(void* pEnt, s32 nVal);
void CAI_BaseNPC_ClearNavFlags_B5(void* pEnt, s32 nVal);
void FieldOp_EC01C0(void* pEnt, s32 nVal);
void CAI_BaseNPC_SetActiveCounter_B5(void* pEnt, s32 nVal);
void AI_MethodInt_140EC0AB0(void* pEnt, s32 nVal);
void Net_Set_140e980f0(void* pEnt, s32 nVal);
void AI_MethodVec_140EB9D40(void* pEnt, const f32* pVec);
void CAI_SetTargetPosMode2(void* pEnt, const f32* pVec);
void CAI_SetTargetPosMode1(void* pEnt, const f32* pVec);
void AI_MethodVec_140EBD7D0(void* pEnt, const f32* pVec);
void InitAssaultBehavior_140EBD4F0(void* pEnt, const f32* pVec);
s32 AI_MethodVM_140EBD9D0(void* pEnt, VM* v);
s32 CAI_PushVectorArg4(void* pEnt, VM* v);
s32 CAI_PushVectorArg10(void* pEnt, VM* v);
s32 Script_GetSquadPosition_140EBFC40(void* pEnt, VM* v);
void CAI_SetFlags5BF8(void* pEnt, s32 nVal, bool bVal);
void CAI_SetNavCapabilityBits(void* pEnt, s32 nVal, bool bVal);
void CAI_SetFlags5BFC(void* pEnt, s32 nVal, bool bVal);
void CAI_ValidateModifierIndex(void* pEnt, s32 nVal, bool bVal);
bool Ai_HasFlags_140ec02c0(void* pEnt, s32 nVal);
bool CAI_HasNavCapabilityBits(void* pEnt, s32 nVal);
bool Ai_HasFlags_140ec0270(void* pEnt, s32 nVal);
bool HasModifier_140EBF220(void* pEnt, s32 nVal);
void IgnoreVectorPair_1401B3280(void* pEnt, const f32* pA, const f32* pB);
void InitAssaultBehavior_140EBD560(void* pEnt, const f32* pA, const f32* pB);
void CAI_BaseNPC_PlayNamedSeq_B15(void* pEnt, const char* pszStr, bool bVal);
void AddSequenceLayer_140EB9A30(void* pEnt, const char* pszStr, bool bVal);
void AI_PlayActivityAtPoint_140EBA200(void* pEnt, const char* pszStr, const f32* pA, const f32* pB, f32 flVal);
void AI_MethodStrVecVecFloat_140EB9EA0(void* pEnt, const char* pszStr, const f32* pA, const f32* pB, f32 flVal);
void CAI_BaseNPC_SetRangePairB_B5(void* pEnt, f32 flA, f32 flB);
void CAI_BaseNPC_SetRangePairA_B5(void* pEnt, f32 flA, f32 flB);
}

// Vector arguments occupy the last three lanes of a stack slot.
static FORCEINLINE const float* VectorArgument(const Value& arg)
{
    return reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&arg) + sizeof(u32));
}

template<class Method>
static FORCEINLINE int CallVec(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    method(pEnt, VectorArgument(v->args[1]));
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallVM(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    s32 nRet = method(pEnt, v);
    return Finish(v, nRet);
}

template<class Method>
static FORCEINLINE int CallIntBool(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    s32 nFlag = pBase[2].integer;
    s32 nVal = (pBase[1].type == 0x5000002u) ? pBase[1].integer : (s32)pBase[1].number;
    method(pEnt, nVal, nFlag != 0);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallIntRetBool(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    s32 nVal = (pBase[1].type == 0x5000002u) ? pBase[1].integer : (s32)pBase[1].number;
    SQ_PushBool_141061CD0(v, method(pEnt, nVal));
    return Finish(v, 1);
}

template<class Method>
static FORCEINLINE int CallVecVec(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    method(pEnt, VectorArgument(pBase[1]), VectorArgument(pBase[2]));
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallStrBool(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    method(pEnt, pBase[1].stringObject + 0x40, pBase[2].integer != 0);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallStrVecVecFloat(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    f32 flVal = (pBase[4].type == 0x5000004u) ? pBase[4].number : (f32)pBase[4].integer;
    method(pEnt, pBase[1].stringObject + 0x40, VectorArgument(pBase[2]), VectorArgument(pBase[3]), flVal);
    return Finish(v, 0);
}

template<class Method>
static FORCEINLINE int CallFloatFloat(VM* v, Method method)
{
    void* pEnt;
    if (!SQ_GetReceiver_1410586E0(v, &pEnt))
        return -1;
    Value* pBase = v->args;
    f32 flB = (pBase[2].type == 0x5000004u) ? pBase[2].number : (f32)pBase[2].integer;
    f32 flA = (pBase[1].type == 0x5000004u) ? pBase[1].number : (f32)pBase[1].integer;
    method(pEnt, flA, flB);
    return Finish(v, 0);
}
}

// @decomp va=0x140f393a0 symbol=SQBind_AI_140f393a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f393a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f393a0(VM* v)
{
    return QueryReceiverBool(v, CAI_GetSettingsField18E4);
}

// @decomp va=0x140f399b0 symbol=SQBind_AI_140f399b0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f399b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f399b0(VM* v)
{
    return QueryReceiverBool(v, Ai_Check_140ea3d20);
}

// @decomp va=0x140f39a80 symbol=SQBind_AI_140f39a80 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39a80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39a80(VM* v)
{
    return QueryReceiverBool(v, CanUseNavigationTransition);
}

// @decomp va=0x140f39ae0 symbol=SQBind_AI_140f39ae0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ae0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ae0(VM* v)
{
    return QueryReceiverBool(v, CAI_BaseNPC_CanRunSpecialSched_B5);
}

// @decomp va=0x140f39c90 symbol=SQBind_AI_140f39c90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39c90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39c90(VM* v)
{
    return QueryReceiverBool(v, Ai_ReadBits_140e8e2d0);
}

// @decomp va=0x140f39d50 symbol=SQBind_AI_140f39d50 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39d50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39d50(VM* v)
{
    return QueryReceiverBool(v, Ent_CheckGlobalFlagW12B);
}

// @decomp va=0x140f39db0 symbol=SQBind_AI_140f39db0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39db0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39db0(VM* v)
{
    return QueryReceiverBool(v, CBaseEntity_CheckStateFlag_140B3D8D0);
}

// @decomp va=0x140f39e10 symbol=SQBind_AI_140f39e10 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39e10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39e10(VM* v)
{
    return QueryReceiverBool(v, CWeapon_GetInfoFlagA09);
}

// @decomp va=0x140f39f30 symbol=SQBind_AI_140f39f30 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39f30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39f30(VM* v)
{
    return QueryReceiverBool(v, Ai_Read_140e81610);
}

// @decomp va=0x140f3a480 symbol=SQBind_AI_140f3a480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a480(VM* v)
{
    return QueryReceiverBool(v, Ai_Read_140e815d0);
}

// @decomp va=0x140f3b540 symbol=SQBind_AI_140f3b540 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b540 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b540(VM* v)
{
    return QueryReceiverBool(v, CAI_BaseNPC_HasFlag6000_B5);
}

// @decomp va=0x140f3d7a0 symbol=SQBind_AI_140f3d7a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d7a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d7a0(VM* v)
{
    return QueryReceiverBool(v, Ai_Read_140e815c0);
}

// @decomp va=0x140f3dc40 symbol=SQBind_AI_140f3dc40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3dc40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3dc40(VM* v)
{
    return QueryReceiverBool(v, Ai_Check_140e81380);
}

// @decomp va=0x140f39400 symbol=SQBind_AI_140f39400 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39400 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39400(VM* v)
{
    return PushReceiverResult(v, CAI_GetSettingsField1870, SQ_PushHandle_1405A8FB0);
}

// @decomp va=0x140f3ba00 symbol=SQBind_AI_140f3ba00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ba00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ba00(VM* v)
{
    return PushReceiverResult(v, CAI_BaseNPC_GetHintEnemy_B5, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3ba60 symbol=SQBind_AI_140f3ba60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ba60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ba60(VM* v)
{
    return PushReceiverResult(v, Server_ResolveHandle_140ebfbf0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3bea0 symbol=SQBind_AI_140f3bea0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bea0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bea0(VM* v)
{
    return PushReceiverResult(v, Server_ResolveHandle_140e81590, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3bf00 symbol=SQBind_AI_140f3bf00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bf00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bf00(VM* v)
{
    return PushReceiverResult(v, Server_ResolveHandle_140ebf6e0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3bf60 symbol=SQBind_AI_140f3bf60 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bf60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bf60(VM* v)
{
    return PushReceiverResult(v, AI_NearestCandidate_140EBF470, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3bfc0 symbol=SQBind_AI_140f3bfc0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3bfc0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3bfc0(VM* v)
{
    return PushReceiverResult(v, AI_GetSecondaryLinkedEntity, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3c020 symbol=SQBind_AI_140f3c020 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c020 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c020(VM* v)
{
    return PushReceiverResult(v, AI_GetPrimaryLinkedEntity, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3c1e0 symbol=SQBind_AI_140f3c1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c1e0(VM* v)
{
    return PushReceiverResult(v, GetVector_140F43434, sq_pushvector_141061D30);
}

// @decomp va=0x140f3c240 symbol=SQBind_AI_140f3c240 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c240(VM* v)
{
    return PushReceiverResult(v, GetVector_140F4341C, sq_pushvector_141061D30);
}

// @decomp va=0x140f3c2a0 symbol=SQBind_AI_140f3c2a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c2a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c2a0(VM* v)
{
    return PushReceiverResult(v, Interface_Forward_140EBF3E0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3d240 symbol=SQBind_AI_140f3d240 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d240 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d240(VM* v)
{
    return PushReceiverResult(v, GetFollowTarget_140EBD2F0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x140f3a2c0 symbol=SQBind_AI_140f3a2c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a2c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a2c0(VM* v)
{
    return CallReceiverInt(v, CAI_BaseNPC_SetNavFlags_B5);
}

// @decomp va=0x140f3a330 symbol=SQBind_AI_140f3a330 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a330 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a330(VM* v)
{
    return CallReceiverInt(v, Ai_Set_140ec01f0);
}

// @decomp va=0x140f3a3a0 symbol=SQBind_AI_140f3a3a0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a3a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a3a0(VM* v)
{
    return CallReceiverInt(v, CAI_BaseNPC_ClearNavFlags_B5);
}

// @decomp va=0x140f3a410 symbol=SQBind_AI_140f3a410 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a410 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a410(VM* v)
{
    return CallReceiverInt(v, FieldOp_EC01C0);
}

// @decomp va=0x140f3aa00 symbol=SQBind_AI_140f3aa00 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aa00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aa00(VM* v)
{
    return CallReceiverInt(v, CAI_BaseNPC_SetActiveCounter_B5);
}

// @decomp va=0x140f3aed0 symbol=SQBind_AI_140f3aed0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3aed0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3aed0(VM* v)
{
    return CallReceiverInt(v, AI_MethodInt_140EC0AB0);
}

// @decomp va=0x140f3d9d0 symbol=SQBind_AI_140f3d9d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d9d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d9d0(VM* v)
{
    return CallReceiverInt(v, Net_Set_140e980f0);
}

// @decomp va=0x140f39070 symbol=SQBind_AI_140f39070 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39070 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39070(VM* v)
{
    return CallVec(v, AI_MethodVec_140EB9D40);
}

// @decomp va=0x140f3abe0 symbol=SQBind_AI_140f3abe0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3abe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3abe0(VM* v)
{
    return CallVec(v, CAI_SetTargetPosMode2);
}

// @decomp va=0x140f3ac40 symbol=SQBind_AI_140f3ac40 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3ac40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3ac40(VM* v)
{
    return CallVec(v, CAI_SetTargetPosMode1);
}

// @decomp va=0x140f3d120 symbol=SQBind_AI_140f3d120 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d120 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d120(VM* v)
{
    return CallVec(v, AI_MethodVec_140EBD7D0);
}

// @decomp va=0x140f3d180 symbol=SQBind_AI_140f3d180 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d180 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d180(VM* v)
{
    return CallVec(v, InitAssaultBehavior_140EBD4F0);
}

// @decomp va=0x140f367e0 symbol=SQBind_AI_140f367e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f367e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f367e0(VM* v)
{
    return CallVM(v, AI_MethodVM_140EBD9D0);
}

// @decomp va=0x140f36b20 symbol=SQBind_AI_140f36b20 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36b20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36b20(VM* v)
{
    return CallVM(v, CAI_PushVectorArg4);
}

// @decomp va=0x140f36b70 symbol=SQBind_AI_140f36b70 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36b70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36b70(VM* v)
{
    return CallVM(v, CAI_PushVectorArg10);
}

// @decomp va=0x140f36bc0 symbol=SQBind_AI_140f36bc0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f36bc0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f36bc0(VM* v)
{
    return CallVM(v, Script_GetSquadPosition_140EBFC40);
}

// @decomp va=0x140f3a070 symbol=SQBind_AI_140f3a070 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a070 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a070(VM* v)
{
    return CallIntBool(v, CAI_SetFlags5BF8);
}

// @decomp va=0x140f3a1e0 symbol=SQBind_AI_140f3a1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a1e0(VM* v)
{
    return CallIntBool(v, CAI_SetNavCapabilityBits);
}

// @decomp va=0x140f3a250 symbol=SQBind_AI_140f3a250 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a250 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a250(VM* v)
{
    return CallIntBool(v, CAI_SetFlags5BFC);
}

// @decomp va=0x140f3c500 symbol=SQBind_AI_140f3c500 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c500 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c500(VM* v)
{
    return CallIntBool(v, CAI_ValidateModifierIndex);
}

// @decomp va=0x140f39ff0 symbol=SQBind_AI_140f39ff0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39ff0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39ff0(VM* v)
{
    return CallIntRetBool(v, Ai_HasFlags_140ec02c0);
}

// @decomp va=0x140f3a0e0 symbol=SQBind_AI_140f3a0e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a0e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a0e0(VM* v)
{
    return CallIntRetBool(v, CAI_HasNavCapabilityBits);
}

// @decomp va=0x140f3a160 symbol=SQBind_AI_140f3a160 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3a160 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3a160(VM* v)
{
    return CallIntRetBool(v, Ai_HasFlags_140ec0270);
}

// @decomp va=0x140f3c480 symbol=SQBind_AI_140f3c480 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3c480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3c480(VM* v)
{
    return CallIntRetBool(v, HasModifier_140EBF220);
}

// @decomp va=0x140f38bb0 symbol=SQBind_AI_140f38bb0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38bb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38bb0(VM* v)
{
    return CallVecVec(v, IgnoreVectorPair_1401B3280);
}

// @decomp va=0x140f3d1e0 symbol=SQBind_AI_140f3d1e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3d1e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3d1e0(VM* v)
{
    return CallVecVec(v, InitAssaultBehavior_140EBD560);
}

// @decomp va=0x140f38f90 symbol=SQBind_AI_140f38f90 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f38f90 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f38f90(VM* v)
{
    return CallStrBool(v, CAI_BaseNPC_PlayNamedSeq_B15);
}

// @decomp va=0x140f39000 symbol=SQBind_AI_140f39000 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f39000 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f39000(VM* v)
{
    return CallStrBool(v, AddSequenceLayer_140EB9A30);
}

// @decomp va=0x140f390d0 symbol=SQBind_AI_140f390d0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f390d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f390d0(VM* v)
{
    return CallStrVecVecFloat(v, AI_PlayActivityAtPoint_140EBA200);
}

// @decomp va=0x140f391e0 symbol=SQBind_AI_140f391e0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f391e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f391e0(VM* v)
{
    return CallStrVecVecFloat(v, AI_MethodStrVecVecFloat_140EB9EA0);
}

// @decomp va=0x140f3b6c0 symbol=SQBind_AI_140f3b6c0 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b6c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b6c0(VM* v)
{
    return CallFloatFloat(v, CAI_BaseNPC_SetRangePairB_B5);
}

// @decomp va=0x140f3b750 symbol=SQBind_AI_140f3b750 status=cleaned name=CAI_ScriptBind::SQBind_AI_140f3b750 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 SQBind_AI_140f3b750(VM* v)
{
    return CallFloatFloat(v, CAI_BaseNPC_SetRangePairA_B5);
}
