// @decomp-flags /GA
// @decomp-remove-flags /GT
// Static client Squirrel script function registration tables.
#include "tier0/platform.h"
#include "vscript/script_registration.h"
#include <emmintrin.h>

namespace ClientScriptRegistration
{
using ScriptFuncBinding = ScriptRegistration::InitializedBinding;
extern "C" void* InitIntVectorStorage_1401E9980(ScriptRegistration::ParamVec* v, int nGrow, s64 nInit);

struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
};

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    InitIntVectorStorage_1401E9980(&m_ParamVec, 0, 0);
    m_ParamVec.m_Size = 0;
    _mm_store_si128(reinterpret_cast<__m128i*>(&m_pszDescription), _mm_setzero_si128());
    m_pszFunction = nullptr;
    m_pszArgTypes = nullptr;
    m_b28 = 1;
    m_bIsStatic = 0;
    m_nReturnType = 0x21;
    m_pParamTypes = nullptr;
    m_nParamCount = 0;
}

}

namespace ClientStaticScriptRegA
{
using namespace ClientScriptRegistration;

extern "C"
{
    extern void* g_W11RegStatus_VM_14D4151F0;
    extern void* g_W11RegStatus_VM_14D4D9700;
    void CheckSystemState_1407A7F70();
    void SqValidateAndRegisterStr();
    void SqFormatAndRegisterStr();
    void SQ_ClientGlobal_str1_7a8110();
    void H1_7AEC60();
    void SQ_Client_if_bool0_845180();
    void SQ_Client_if_bool0_8451e0();
    void SQ_Client_if_bool0_845240();
    void SQ_Client_if_bool0_8452a0();
    void SQ_Client_if_bool0_845300();
    void SQ_Client_if_bool0_845360();
    void SQ_Client_if_bool0_8453c0();
    void SQ_RequestFriend_140845420();
    void Adapter_DoInviteToParty_1408454C0();
    void Adapter_GetTotalPendingPlayersLoading_140845530();
    void Adapter_GetTotalPendingPlayersConnecting_140845810();
    void Adapter_GetTotalPendingPlayersReserved_140845AF0();
    void SqTeam_GetStatB40();
    void SqTeam_GetStatB3C();
    void SqTeam_GetStatB38();
    void SQ_Client_ent_bool_8460a0();
    void SqIsLevelActiveAndValid();
    void SQ_ClientGlobal_str0_846190();
    void ES1_847750();
    void SQ_ClientReadFloat_8477A0();
    void SQ_Client_if_bool0_847840();
    void SQ_Client_if_bool0_8478a0();
    void SQ_ClientGlobal_str1_847900();
    void SQ_ClientGlobal_bool0_847950();
    void SQ_ClientGlobal_void0_8479a0();
    void SQ_ClientGlobal_void0_8479e0();
    void SQ_ClientGlobal_str1_847a20();
    void Adapter_Dev_DamageDef_GetSettingByKeyField_1408FA3D0();
    void SQ_Client_GetDamageDefFlag();
    void SQ_Client_GetDamageDefName();
    void SqGetSlotDescName();
    void SQ_ClientReadInt_8FA730();
    void SqDoSlotActionA();
    void SqDoSlotActionB();
    void SQ_TypedReadIndexedFloat_1408FA8E0();
    void SQ_TypedReadIndexedFloat_1408FA9B0();
    void Script_StatusEffect_IsPaused_1408FAA80();
    void SQ_ClientReadInt_8FAC10();
    void sub_1408facf0();
    void SQStatusEffect_SetNewDuration_1408FAD80();
    void ScriptEntityQuery_1408FAE20();
    void SQ_TypedReadIndexedFloat_1408FAEF0();
    void SQ_TypedReadIndexedFloat_1408FAFC0();
    void Adapter_StatusEffect_StopAll_1408FB090();
    void Adapter_StatusEffect_StopAllOfType_1408FB250();
    void sub_1408fb4b0();
    void SQStatusEffect_AddEndless_1408FB540();
    void SQ_StartStatusEffect_1408FB620();
    void SQ_QueryEntityVector_1408FDEF0();
    void SQEntity_ApplyFloat_1408FE0F0();
    void SQ_ApplyEntityValues_1408FE170();
    void SQ_ClientReadFloat_8FE240();
    void SQ_QueryEntityValue_1408FE340();
    void SQ_QueryEntityValue_1408FE460();
    void SQ_QueryVector_1408FE580();
}

// @decomp va=0x14089ec20 symbol=RegisterStatusEffectScriptFuncs_14089EC20 status=cleaned name=RegisterStatusEffectScriptFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterStatusEffectScriptFuncs_14089EC20(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Adds a status effect that will stop automatically after a given time. Applies the effect immediately and returns a handle to it (or SE_INVALID_HANDLE if code could not allocate a new status effect). This can cause mispredictions on players if the effect is only applied on the server, but is safe to use if the status doesn't affect player movement or weapon usage, or if it's called in predicted client script too (like a weapon attack callback).";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszArgTypes = "entity ent, int eStatusEffect, float severity01, float duration, float easeOut";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszScriptName = "StatusEffect_AddTimed";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszFunction = "Script_StatusEffect_AddTimed";
        s_bind_0.m_pszReturnType = "int";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.ReserveParameters(5);
        s_bind_0.m_ParamVec.AddParameter(13);
        s_bind_0.m_ParamVec.AddParameter(5);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_pAdapter = (void*)&SQ_StartStatusEffect_1408FB620;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Adds a status effect. Returns SE_INVALID_HANDLE if code could not allocate a new status effect.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszArgTypes = "entity ent, int eStatusEffect, float severity01";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszScriptName = "StatusEffect_AddEndless";
        s_bind_1.m_pszFunction = "Script_StatusEffect_AddEndless";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = "int";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        s_bind_1.m_ParamVec.ReserveParameters(3);
        s_bind_1.m_ParamVec.AddParameter(13);
        s_bind_1.m_ParamVec.AddParameter(5);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_pAdapter = (void*)&SQStatusEffect_AddEndless_1408FB540;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Stops a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszArgTypes = "entity ent, int effectHandle";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszScriptName = "StatusEffect_Stop";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszFunction = "Script_StatusEffect_Stop";
        s_bind_2.m_pszReturnType = "bool";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 6;
        s_bind_2.m_ParamVec.ReserveParameters(2);
        s_bind_2.m_ParamVec.AddParameter(13);
        s_bind_2.m_ParamVec.AddParameter(5);
        s_bind_2.m_pAdapter = (void*)&sub_1408fb4b0;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Stops all status effects of a given type. Returns the number that were stopped.";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "StatusEffect_StopAllOfType";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_pszFunction = "Script_StatusEffect_StopAllOfType";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = "int";
        s_bind_3.m_pszArgTypes = "entity ent, int eStatusEffect";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 5;
        s_bind_3.m_ParamVec.ReserveParameters(2);
        s_bind_3.m_ParamVec.AddParameter(13);
        s_bind_3.m_ParamVec.AddParameter(5);
        s_bind_3.m_pAdapter = (void*)&Adapter_StatusEffect_StopAllOfType_1408FB250;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszDescription = "Stops all status effects regardless of type";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszReturnType = "void";
        *(u64*)&s_bind_4.m_nParamCount = 0;
        s_bind_4.m_pszScriptName = "StatusEffect_StopAll";
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszFunction = "Script_StatusEffect_StopAll";
        s_bind_4.m_pszArgTypes = "entity ent";
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_ParamVec.ReserveParameters(1);
        s_bind_4.m_ParamVec.AddParameter(13);
        s_bind_4.m_pAdapter = (void*)&Adapter_StatusEffect_StopAll_1408FB090;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszDescription = "Gets the max severity of a given status effect type";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_pszScriptName = "StatusEffect_GetSeverity";
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_pszFunction = "Script_StatusEffect_GetSeverity";
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = "float";
        s_bind_5.m_pszArgTypes = "entity ent, int eStatusEffect";
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 1;
        s_bind_5.m_ParamVec.ReserveParameters(2);
        s_bind_5.m_ParamVec.AddParameter(13);
        s_bind_5.m_ParamVec.AddParameter(5);
        s_bind_5.m_pAdapter = (void*)&SQ_TypedReadIndexedFloat_1408FAFC0;
        Register_141058EA0(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Gets the longest time remaining of a given status effect type";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "StatusEffect_GetTimeRemaining";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_pszFunction = "Script_StatusEffect_GetTimeRemaining";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = "float";
        s_bind_6.m_pszArgTypes = "entity ent, int eStatusEffect";
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 1;
        s_bind_6.m_ParamVec.ReserveParameters(2);
        s_bind_6.m_ParamVec.AddParameter(13);
        s_bind_6.m_ParamVec.AddParameter(5);
        s_bind_6.m_pAdapter = (void*)&SQ_TypedReadIndexedFloat_1408FAEF0;
        Register_141058EA0(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszReturnType = "array< float >";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_pszScriptName = "StatusEffect_GetAllSeverity";
        s_bind_7.m_pszFunction = "Script_StatusEffect_GetAllSeverity";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszArgTypes = "entity ent";
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 36;
        s_bind_7.m_ParamVec.ReserveParameters(1);
        s_bind_7.m_ParamVec.AddParameter(13);
        s_bind_7.m_pAdapter = (void*)&ScriptEntityQuery_1408FAE20;
        Register_141058EA0(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Overrides the current duration of the given effect handle";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszArgTypes = "entity ent, int effectHandle, float newDuration";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_pszScriptName = "StatusEffect_SetDuration";
        s_bind_8.m_pszFunction = "Script_StatusEffect_SetDuration";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = "bool";
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 6;
        s_bind_8.m_ParamVec.ReserveParameters(3);
        s_bind_8.m_ParamVec.AddParameter(13);
        s_bind_8.m_ParamVec.AddParameter(5);
        s_bind_8.m_ParamVec.AddParameter(1);
        s_bind_8.m_pAdapter = (void*)&SQStatusEffect_SetNewDuration_1408FAD80;
        Register_141058EA0(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Pauses or unpauses a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszArgTypes = "entity ent, int effectHandle, bool pauseState";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszScriptName = "StatusEffect_SetPauseState";
        s_bind_9.m_pszFunction = "Script_StatusEffect_SetPauseState";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = "bool";
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 6;
        s_bind_9.m_ParamVec.ReserveParameters(3);
        s_bind_9.m_ParamVec.AddParameter(13);
        s_bind_9.m_ParamVec.AddParameter(5);
        s_bind_9.m_ParamVec.AddParameter(6);
        s_bind_9.m_pAdapter = (void*)&sub_1408facf0;
        Register_141058EA0(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Pauses or unpauses all status effects of a given type. Returns the number that were stopped.";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszReturnType = "int";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszArgTypes = "entity ent, int eStatusEffect, bool pauseState";
        s_bind_10.m_pszScriptName = "StatusEffect_SetPauseStateForAllOfType";
        s_bind_10.m_pszFunction = "Script_StatusEffect_SetPauseStateForAllOfType";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 5;
        s_bind_10.m_ParamVec.ReserveParameters(3);
        s_bind_10.m_ParamVec.AddParameter(13);
        s_bind_10.m_ParamVec.AddParameter(5);
        s_bind_10.m_ParamVec.AddParameter(6);
        s_bind_10.m_pAdapter = (void*)&SQ_ClientReadInt_8FAC10;
        Register_141058EA0(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Given a handle to a status effect, checks if it is paused";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszArgTypes = "entity ent, int effectHandle";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszScriptName = "StatusEffect_IsPaused";
        s_bind_11.m_pszFunction = "Script_StatusEffect_IsPaused";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = "bool";
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 6;
        s_bind_11.m_ParamVec.ReserveParameters(2);
        s_bind_11.m_ParamVec.AddParameter(13);
        s_bind_11.m_ParamVec.AddParameter(5);
        s_bind_11.m_pAdapter = (void*)&Script_StatusEffect_IsPaused_1408FAA80;
        Register_141058EA0(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pszDescription = "Gets the max severity of a given status effect type, ignoring paused status effects";
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_pszScriptName = "StatusEffect_GetSeverity_IgnorePaused";
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_pszFunction = "Script_StatusEffect_GetSeverity_IgnorePaused";
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = "float";
        s_bind_12.m_pszArgTypes = "entity ent, int eStatusEffect";
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_nReturnType = 1;
        s_bind_12.m_ParamVec.ReserveParameters(2);
        s_bind_12.m_ParamVec.AddParameter(13);
        s_bind_12.m_ParamVec.AddParameter(5);
        s_bind_12.m_pAdapter = (void*)&SQ_TypedReadIndexedFloat_1408FA9B0;
        Register_141058EA0(vm, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszDescription = "Gets the longest time remaining of a given status effect type, ignoring paused status effects";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_pszScriptName = "StatusEffect_GetTimeRemaining_IgnorePaused";
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_pszFunction = "Script_StatusEffect_GetTimeRemaining_IgnorePaused";
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = "float";
        s_bind_13.m_pszArgTypes = "entity ent, int eStatusEffect";
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 1;
        s_bind_13.m_ParamVec.ReserveParameters(2);
        s_bind_13.m_ParamVec.AddParameter(13);
        s_bind_13.m_ParamVec.AddParameter(5);
        s_bind_13.m_pAdapter = (void*)&SQ_TypedReadIndexedFloat_1408FA8E0;
        Register_141058EA0(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszDescription = "Registers a script callback to be called on any entity that receives this status effect. Will be called even at kill replay boundaries and for late joining players; actuallyChanged is false in these cases.";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "StatusEffect_RegisterEnabledCallback";
        *(u64*)&s_bind_14.m_nParamCount = 0;
        s_bind_14.m_pszFunction = "Script_StatusEffect_RegisterEnabledCallback";
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = "void";
        s_bind_14.m_pszArgTypes = "int eStatusEffect, void functionref( entity ent, int eStatusEffect, bool actuallyChanged )";
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_ParamVec.ReserveParameters(2);
        s_bind_14.m_ParamVec.AddParameter(5);
        s_bind_14.m_ParamVec.AddParameter(35);
        s_bind_14.m_pAdapter = (void*)&SqDoSlotActionB;
        Register_141058EA0(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pszDescription = "Registers a script callback to be called on any entity that loses this status effect. Will be called even at kill replay boundaries; actuallyChanged is false in this case.";
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_pszScriptName = "StatusEffect_RegisterDisabledCallback";
        *(u64*)&s_bind_15.m_nParamCount = 0;
        s_bind_15.m_pszFunction = "Script_StatusEffect_RegisterDisabledCallback";
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = "void";
        s_bind_15.m_pszArgTypes = "int eStatusEffect, void functionref( entity ent, int eStatusEffect, bool actuallyChanged )";
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_ParamVec.ReserveParameters(2);
        s_bind_15.m_ParamVec.AddParameter(5);
        s_bind_15.m_ParamVec.AddParameter(35);
        s_bind_15.m_pAdapter = (void*)&SqDoSlotActionA;
        Register_141058EA0(vm, &s_bind_15, 0, false, false);
    }
}

// @decomp va=0x140874880 symbol=RegisterClientScriptFuncs_140874880 status=cleaned name=RegisterClientScriptFuncs_874880 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140874880(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 1;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszScriptName = "Skydive_CalculatePitch";
        s_bind_0.m_pszDescription = "";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_pszFunction = "Client_Skydive_CalculatePitch_Script";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.ReserveParameters(4);
        s_bind_0.m_ParamVec.AddParameter(13);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_pAdapter = (void*)&SQ_QueryVector_1408FE580;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "";
        s_bind_1.m_pszScriptName = "Skydive_CalculateYaw";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszFunction = "Client_Skydive_CalculateYaw_Script";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 1;
        s_bind_1.m_ParamVec.ReserveParameters(5);
        s_bind_1.m_ParamVec.AddParameter(13);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_pAdapter = (void*)&SQ_QueryEntityValue_1408FE460;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_pszDescription = "";
        s_bind_2.m_pszScriptName = "Skydive_CalculateSpeed";
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszFunction = "Client_Skydive_CalculateSpeed_Script";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 1;
        s_bind_2.m_ParamVec.ReserveParameters(5);
        s_bind_2.m_ParamVec.AddParameter(13);
        s_bind_2.m_ParamVec.AddParameter(1);
        s_bind_2.m_ParamVec.AddParameter(1);
        s_bind_2.m_ParamVec.AddParameter(1);
        s_bind_2.m_ParamVec.AddParameter(1);
        s_bind_2.m_pAdapter = (void*)&SQ_QueryEntityValue_1408FE340;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_pszDescription = "";
        s_bind_3.m_pszScriptName = "Skydive_CalculateStrafeAngle";
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszFunction = "Client_Skydive_CalculateStrafeAngle_Script";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 1;
        s_bind_3.m_ParamVec.ReserveParameters(4);
        s_bind_3.m_ParamVec.AddParameter(13);
        s_bind_3.m_ParamVec.AddParameter(1);
        s_bind_3.m_ParamVec.AddParameter(1);
        s_bind_3.m_ParamVec.AddParameter(1);
        s_bind_3.m_pAdapter = (void*)&SQ_ClientReadFloat_8FE240;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszScriptName = "Skydive_UpdatePoseParameterTargets";
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszFunction = "Client_Skydive_UpdatePoseParameterTargets_Script";
        s_bind_4.m_pParamTypes = nullptr;
        *(u64*)&s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_ParamVec.ReserveParameters(5);
        s_bind_4.m_ParamVec.AddParameter(13);
        s_bind_4.m_ParamVec.AddParameter(1);
        s_bind_4.m_ParamVec.AddParameter(1);
        s_bind_4.m_ParamVec.AddParameter(1);
        s_bind_4.m_ParamVec.AddParameter(1);
        s_bind_4.m_pAdapter = (void*)&SQ_ApplyEntityValues_1408FE170;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "Skydive_UpdatePoseParameters";
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszFunction = "Client_Skydive_UpdatePoseParameters_Script";
        s_bind_5.m_pParamTypes = nullptr;
        *(u64*)&s_bind_5.m_nParamCount = 0;
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_ParamVec.ReserveParameters(2);
        s_bind_5.m_ParamVec.AddParameter(13);
        s_bind_5.m_ParamVec.AddParameter(1);
        s_bind_5.m_pAdapter = (void*)&SQEntity_ApplyFloat_1408FE0F0;
        Register_141058EA0(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "";
        s_bind_6.m_pszScriptName = "Skydive_CalculateVelocity";
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszFunction = "Client_Skydive_CalculateVelocity_Script";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 3;
        s_bind_6.m_ParamVec.ReserveParameters(9);
        s_bind_6.m_ParamVec.AddParameter(13);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_ParamVec.AddParameter(1);
        s_bind_6.m_pAdapter = (void*)&SQ_QueryEntityVector_1408FDEF0;
        Register_141058EA0(vm, &s_bind_6, 0, false, false);
    }
}

// @decomp va=0x140833ea0 symbol=RegisterClientScriptFuncs_140833EA0 status=cleaned name=RegisterClientScriptFuncs_833EA0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140833EA0(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 34;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns 'party' or 'game' lobby type";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "GetLobbyType";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Client_GetLobbyType";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&SQ_ClientGlobal_str0_846190;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns true if the local player is the party leader.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "AmIPartyLeader";
        s_bind_1.m_pszFunction = "AmIPartyLeader";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_pAdapter = (void*)&SqIsLevelActiveAndValid;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns true if the player passed in is in a party with the local player.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "IsPartyMember";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszFunction = "Script_IsPartyMember";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 6;
        s_bind_2.m_ParamVec.ReserveParameters(1);
        s_bind_2.m_ParamVec.AddParameter(13);
        s_bind_2.m_pAdapter = (void*)&SQ_Client_ent_bool_8460a0;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszScriptName = "GetTeamPendingPlayersReserved";
        s_bind_3.m_pszDescription = "";
        s_bind_3.m_pszFunction = "Script_GetTeamPendingPlayersReserved";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 5;
        s_bind_3.m_ParamVec.ReserveParameters(1);
        s_bind_3.m_ParamVec.AddParameter(5);
        s_bind_3.m_pAdapter = (void*)&SqTeam_GetStatB38;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszScriptName = "GetTeamPendingPlayersConnecting";
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszFunction = "Script_GetTeamPendingPlayersConnecting";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_nReturnType = 5;
        s_bind_4.m_ParamVec.ReserveParameters(1);
        s_bind_4.m_ParamVec.AddParameter(5);
        s_bind_4.m_pAdapter = (void*)&SqTeam_GetStatB3C;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "GetTeamPendingPlayersLoading";
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszFunction = "Script_GetTeamPendingPlayersLoading";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 5;
        s_bind_5.m_ParamVec.ReserveParameters(1);
        s_bind_5.m_ParamVec.AddParameter(5);
        s_bind_5.m_pAdapter = (void*)&SqTeam_GetStatB40;
        Register_141058EA0(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "";
        s_bind_6.m_pszScriptName = "GetTotalPendingPlayersReserved";
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszFunction = "Script_GetTotalPendingPlayersReserved";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 5;
        s_bind_6.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersReserved_140845AF0;
        Register_141058EA0(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszDescription = "";
        s_bind_7.m_pszScriptName = "GetTotalPendingPlayersConnecting";
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszFunction = "Script_GetTotalPendingPlayersConnecting";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 5;
        s_bind_7.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersConnecting_140845810;
        Register_141058EA0(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_pszDescription = "";
        s_bind_8.m_pszScriptName = "GetTotalPendingPlayersLoading";
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszFunction = "Script_GetTotalPendingPlayersLoading";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 5;
        s_bind_8.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersLoading_140845530;
        Register_141058EA0(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Invite people to party.";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszReturnType = "bool";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszArgTypes = "array< string > to_be_invited";
        s_bind_9.m_pszScriptName = "DoInviteToParty";
        s_bind_9.m_pszFunction = "Client_Script_DoInviteToParty";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 6;
        s_bind_9.m_ParamVec.ReserveParameters(1);
        s_bind_9.m_ParamVec.AddParameter(35);
        s_bind_9.m_pAdapter = (void*)&Adapter_DoInviteToParty_1408454C0;
        Register_141058EA0(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Invite person to be friend.";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "DoInviteToBeFriend";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Client_Script_DoInviteTobeFriend";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 6;
        s_bind_10.m_ParamVec.ReserveParameters(1);
        s_bind_10.m_ParamVec.AddParameter(34);
        s_bind_10.m_pAdapter = (void*)&SQ_RequestFriend_140845420;
        Register_141058EA0(vm, &s_bind_10, 0, false, false);
    }
}

// @decomp va=0x1408a36d0 symbol=RegisterClientScriptFuncs_1408A36D0 status=cleaned name=RegisterClientScriptFuncs_8A36D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_1408A36D0()
{
    void* vm = g_W11RegStatus_VM_14D4D9700;
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Get number of damage defs defined";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "DamageDef_GetCount";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "DamageDef_GetCount_Client";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&SQ_ClientReadInt_8FA730;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Get damage def name";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "DamageDef_GetName";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "DamageDef_GetName_Client";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 34;
        s_bind_1.m_ParamVec.ReserveParameters(1);
        s_bind_1.m_ParamVec.AddParameter(5);
        s_bind_1.m_pAdapter = (void*)&SqGetSlotDescName;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszScriptName = "DamageDef_GetObituary";
        s_bind_2.m_pszDescription = "";
        s_bind_2.m_pszFunction = "DamageDef_GetObituary_Client";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        s_bind_2.m_ParamVec.ReserveParameters(1);
        s_bind_2.m_ParamVec.AddParameter(5);
        s_bind_2.m_pAdapter = (void*)&SQ_Client_GetDamageDefName;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_pszDescription = "";
        s_bind_3.m_pszScriptName = "DamageDef_GetDeathProtection";
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszFunction = "DamageDef_GetDeathProtection_Client";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_ParamVec.ReserveParameters(1);
        s_bind_3.m_ParamVec.AddParameter(5);
        s_bind_3.m_pAdapter = (void*)&SQ_Client_GetDamageDefFlag;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszScriptName = "Dev_DamageDef_GetSettingByKeyField";
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszFunction = "Script_DamageDef_GetSettingByKeyField_Client";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_nReturnType = 36;
        s_bind_4.m_ParamVec.ReserveParameters(2);
        s_bind_4.m_ParamVec.AddParameter(5);
        s_bind_4.m_ParamVec.AddParameter(34);
        s_bind_4.m_pAdapter = (void*)&Adapter_Dev_DamageDef_GetSettingByKeyField_1408FA3D0;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
}

// @decomp va=0x140834a00 symbol=RegisterClientScriptFuncs_140834A00 status=cleaned name=RegisterClientScriptFuncs_834A00 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140834A00(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns true if origin is enabled.";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "Origin_IsEnabled";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Script_Origin_IsEnabled";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&SQ_Client_if_bool0_8453c0;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns true if game is up-to-date in Origin.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "Origin_IsUpToDate";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "Script_Origin_IsUpToDate";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_pAdapter = (void*)&SQ_Client_if_bool0_845360;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns true if origin is online. If Origin is not online please grey out \"PLAY\" in the main menu.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "Origin_IsOnline";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszFunction = "Script_Origin_IsOnline";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 6;
        s_bind_2.m_pAdapter = (void*)&SQ_Client_if_bool0_845300;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns true if origin is ready to go. You should block leaving the main menu until this is true. If origin is enabled it needs to be ready before you connect to the party dedi";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "Origin_IsReady";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_pszFunction = "Script_Origin_IsReady";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_pAdapter = (void*)&SQ_Client_if_bool0_8452a0;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszDescription = "Returns true if the Origin session is joinable, eg. if Origin is enabled and we are ready and we have a valid session and our team is not full, and we are not in mp_npe level :D";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszScriptName = "Origin_IsJoinable";
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_pszFunction = "Script_Origin_IsJoinable";
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_nReturnType = 6;
        s_bind_4.m_pAdapter = (void*)&SQ_Client_if_bool0_845240;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszDescription = "Returns true if the Origin overlay is available. Perf is safe to call this function repeatedly as it uses a cached value. Value may dynamically change as the game is running";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_pszScriptName = "Origin_IsOverlayAvailable";
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_pszFunction = "Script_Origin_IsOverlayAvailable";
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 6;
        s_bind_5.m_pAdapter = (void*)&SQ_Client_if_bool0_8451e0;
        Register_141058EA0(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Show the Origin invite friends dialog. Returns false if for some reason it didn't work.";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "Origin_ShowInviteFriendsDialog";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_pszFunction = "Script_Origin_ShowInviteFriendsDialog";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 6;
        s_bind_6.m_pAdapter = (void*)&SQ_Client_if_bool0_845180;
        Register_141058EA0(vm, &s_bind_6, 0, false, false);
    }
}

// @decomp va=0x1407a01e0 symbol=RegisterClientScriptFuncs_1407A01E0 status=cleaned name=RegisterClientScriptFuncs_7A01E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_1407A01E0()
{
    void* vm = g_W11RegStatus_VM_14D4151F0;
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Tells the file system on the client a level to precache.";
        s_bind_0.m_pParamTypes = nullptr;
        *(u64*)&s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_pszScriptName = "ClientPreCacheLevel";
        s_bind_0.m_pszFunction = "ClientPreCacheLevel";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.ReserveParameters(1);
        s_bind_0.m_ParamVec.AddParameter(34);
        s_bind_0.m_pAdapter = (void*)&SQ_ClientGlobal_str1_7a8110;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Pre cache a level during video to fix popping and make loading faster.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "PreCacheLevelDuringVideo";
        s_bind_1.m_pszFunction = "PreCacheLevelDuringVideo";
        *(u64*)&s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_ParamVec.ReserveParameters(1);
        s_bind_1.m_ParamVec.AddParameter(34);
        s_bind_1.m_pAdapter = (void*)&SqFormatAndRegisterStr;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Render the level load screen for this map immediately works best after PreCacheLevelDuringVideo.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "SetLevelNameForLoading";
        s_bind_2.m_pszFunction = "SetLevelNameForLoading";
        *(u64*)&s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_ParamVec.ReserveParameters(1);
        s_bind_2.m_ParamVec.AddParameter(34);
        s_bind_2.m_pAdapter = (void*)&SqValidateAndRegisterStr;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "ClientIsPreCaching";
        s_bind_3.m_pszFunction = "ClientIsPreCaching";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_pAdapter = (void*)&CheckSystemState_1407A7F70;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszDescription = "Tells the file system that a file at the exact path provided must exist in the currently loading VPK.";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszScriptName = "VPKNotifyFile";
        s_bind_4.m_pszFunction = "VPKNotifyFile";
        *(u64*)&s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_ParamVec.ReserveParameters(1);
        s_bind_4.m_ParamVec.AddParameter(34);
        s_bind_4.m_pAdapter = (void*)&H1_7AEC60;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
}

// @decomp va=0x140830850 symbol=RegisterClientScriptFuncs_140830850 status=cleaned name=RegisterClientScriptFuncs_830850 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140830850(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Start searching for a match on this playlist";
        s_bind_0.m_pParamTypes = nullptr;
        *(u64*)&s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_pszScriptName = "StartMatchmaking";
        s_bind_0.m_pszFunction = "StartMatchmaking";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.ReserveParameters(1);
        s_bind_0.m_ParamVec.AddParameter(34);
        s_bind_0.m_pAdapter = (void*)&SQ_ClientGlobal_str1_847a20;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Stop searching for a match";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "StopMatchmaking";
        s_bind_1.m_pszFunction = "StopMatchmaking";
        *(u64*)&s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_pAdapter = (void*)&SQ_ClientGlobal_void0_8479e0;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Cancel searching for a match";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "CancelMatchmaking";
        s_bind_2.m_pszFunction = "CancelMatchmaking";
        *(u64*)&s_bind_2.m_nParamCount = 0;
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_pAdapter = (void*)&SQ_ClientGlobal_void0_8479a0;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns true if we are matchmaking";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "AreWeMatchmaking";
        s_bind_3.m_pszFunction = "AreWeMatchmaking";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_pAdapter = (void*)&SQ_ClientGlobal_bool0_847950;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszDescription = "Indicate to the party what playlist we will be playing. Starts map preloading for single-map playlists.";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_pszScriptName = "SetMatchmakingPlaylist";
        s_bind_4.m_pszFunction = "SetMatchmakingPlaylist";
        *(u64*)&s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_ParamVec.ReserveParameters(1);
        s_bind_4.m_ParamVec.AddParameter(34);
        s_bind_4.m_pAdapter = (void*)&SQ_ClientGlobal_str1_847900;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
}

// @decomp va=0x140830d20 symbol=RegisterClientScriptFuncs_140830D20 status=cleaned name=RegisterClientScriptFuncs_830D20 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140830D20(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns true if the full game is installed. You can't start mp or any sp map but sp_training and sp_crashsite if this is false.";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "IsGameFullyInstalled";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Client_IsGameFullyInstalled";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = "bool";
        s_bind_0.m_pszArgTypes = "";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&SQ_Client_if_bool0_8478a0;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns true if the game is partially installed. You can't start sp training if this is false.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "IsGamePartiallyInstalled";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "Client_IsGamePartiallyInstalled";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = "bool";
        s_bind_1.m_pszArgTypes = "";
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_pAdapter = (void*)&SQ_Client_if_bool0_847840;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns fraction 0.0 to 1.0 of downloading of full game progress.";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszReturnType = "float";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszScriptName = "GetGameFullyInstalledProgress";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszFunction = "Client_GetGameFullyInstalledProgress";
        s_bind_2.m_pszArgTypes = "";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 1;
        s_bind_2.m_pAdapter = (void*)&SQ_ClientReadFloat_8477A0;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns whether there are assets loaded from before the game was fully installed--i.e., we need to restart or reload rpaks.";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "HasNonFullyInstalledAssetsLoaded";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_pszFunction = "Client_HasNonFullyInstalledAssetsLoaded";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = "bool";
        s_bind_3.m_pszArgTypes = "";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 6;
        s_bind_3.m_pAdapter = (void*)&ES1_847750;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
}
} // namespace ClientStaticScriptRegA

namespace ClientStaticScriptRegB
{
using namespace ClientScriptRegistration;

extern "C"
{
    extern void* g_W11RegClient_VM_14D4D9700;
    void ClientRegSub_82DA70(void* vm);
    void ClientRegSub_830850(void* vm);
    void ClientRegSub_833EA0(void* vm);
    void ClientRegSub_834A00(void* vm);
    void ClientRegSub_8A36D0();
    void ClientAdapter_Unused_1407A7580();
    void ClientAdapter_Unused_1407A79C0();
    void ClientAdapter_Unused_1407A7BA0();
    void ClientAdapter_Unused_1407A9750();
    void ClientAdapter_Unused_1407AA450();
    void ClientAdapter_Unused_1407AA4D0();
    void ClientAdapter_Unused_1407AA580();
    void ES1_7AD660();
    void H1_7AEC60();
    void ClientAdapter_Unused_7AEC60_b();
    void ClientAdapter_Unused_140843750();
    void ClientAdapter_Unused_843750_b();
    void ClientAdapter_Unused_843750_c();
    void ClientAdapter_Unused_1408437D0();
    void ClientAdapter_Unused_140843840();
    void ClientAdapter_Unused_140843900();
    void ClientAdapter_Unused_1408439B0();
    void ClientAdapter_Unused_140843A90();
    void ClientAdapter_Unused_140843B20();
    void ClientAdapter_Unused_140843C30();
    void ClientAdapter_Unused_140843D40();
    void ClientAdapter_Unused_140843E20();
    void ClientAdapter_Unused_140843F00();
    void ClientAdapter_Unused_140843FB0();
    void ClientAdapter_Unused_140844090();
    void ClientAdapter_Unused_140844170();
    void ClientAdapter_Unused_140844250();
    void ClientAdapter_Unused_1408442F0();
    void ClientAdapter_Unused_1408443D0();
    void ClientAdapter_Unused_1408444B0();
    void ClientAdapter_Unused_1408445C0();
    void ClientAdapter_Unused_1408446A0();
    void ClientAdapter_Unused_140844780();
    void ClientAdapter_Unused_140844860();
    void ClientAdapter_Unused_1408448F0();
    void ClientAdapter_Unused_140844960();
    void ClientAdapter_Unused_1408449D0();
    void ClientAdapter_Unused_140844A40();
    void ClientAdapter_Unused_140844A90();
    void ClientAdapter_Unused_140844AE0();
    void ClientAdapter_Unused_140844B50();
    void ClientAdapter_Unused_140844C00();
    void ClientAdapter_Unused_140844CB0();
    void ClientAdapter_Unused_140844D60();
    void ClientAdapter_Unused_140844E10();
    void ClientAdapter_Unused_140844E70();
    void ClientAdapter_Unused_140844F10();
    void ClientAdapter_Unused_140844FA0();
    void ClientAdapter_Unused_140845030();
    void ClientAdapter_Unused_1408450B0();
    void ClientAdapter_Unused_140845130();
    void SQ_ClientReadInt_847A70();
    void SQ_ClientReadInt_847B20();
    void SQ_ClientReadFloat_847BD0();
    void SQ_ClientReadInt_847C90();
    void ES1_847D40();
    void SQ_Client4_gen_call_847da0();
    void SQ_ClientReadFloat_847E10();
    void SQ_ClientReadInt_847ED0();
    void SQ_Vec2Bool_140847F90();
    void SQ_Client4_gen_call_848000();
    void SQ_Client4_gen_call_848070();
    void SQ_ClientGlobal_str0_8480e0();
    void SQ_Client4_gen_call_848140();
    void Client_SQ_LookupString_1408481B0();
    void SQ_ReadGlobal_140848220();
    void SQ_Client4_gen_call_8482b0();
    void SQ_ClientGlobal_bool0_848320();
    void SQ_Client_if_bool0_848370();
    void SQ_Client_if_bool0_8483d0();
    void Script_ReadNamedValue_140848430();
    void SQ_ReadGlobal_1408484D0();
    void SQ_Client4_gen_call_848560();
    void SQ_Client4_gen_call_8485f0();
    void SQ_ClientReadInt_848670();
    void SQ_ReadIndexed_140848720();
    void ScriptGetGamemodeVar_1408487D0();
    void Client_SQ_GetStringByKey_140848850();
    void SQ_Client4_gen_call_8488d0();
    void SQ_Client4_gen_call_848940();
    void Script_ReadNamedValue_1408489B0();
    void SQ_ReadGlobal_140848A50();
    void SQ_ClientGlobal_vm_call_8ed4e0();
    void SQ_Client_8ed520();
    void SQ_Client_8ed560();
    void SQ_ClientGlobal_vm_call_8ed5a0();
    void SQ_ClientGlobal_vm_call_8ed5e0();
    void Script_TraceWorld_1408ED620();
    void SQ_ClientGlobal_vm_call_8ed740();
    void Script_TraceFraction_1408ED780();
    void SQ_ClientGlobal_vm_call_8ed950();
    void SQ_ClientGlobal_vm_call_8ed990();
    void SQ_ClientGlobal_vm_call_8ed9d0();
    void SQ_ClientGlobal_vm_call_8eda10();
    void SQ_ClientGlobal_vm_call_8eda50();
    void EntityNode_UpdateAndRemove_1408EDA90();
    void Sq_PushPairAndCheck_1408EDAD0();
    void Adapter_DeferredTraceLineSimple_1408EDB10();
    void SQ_ClientGlobal_vm_call_8edc20();
    void SQ_ClientGlobal_vm_call_8edc60();
    void SQ_ClientGlobal_vm_call_8edca0();
    void SQ_ClientGlobal_vm_call_8edce0();
    void SQ_ClientGlobal_vm_call_8edd20();
    void SQ_ClientGlobal_vm_call_8edd60();
    void SQN_8FA170();
    void ScriptTestSegment_1408FA200();
    void SqPushCall8b6f00();
    void SQ_Client4_gen_call_8fa340();
}

// @decomp va=0x14082da70 symbol=RegisterClientExtraScriptFuncs_14082DA70 status=cleaned name=RegisterClientExtraScriptFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientExtraScriptFuncs_14082DA70(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 5;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "Returns the number of gamemodes in the current playlist";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "Client_GetCurrentPlaylistGamemodesCount";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&SQ_ReadGlobal_140848A50;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Returns the number of gamemodes in the specified playlist";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszScriptName = "GetPlaylistGamemodesCount";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszFunction = "Client_GetPlaylistGamemodesCount";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 5;
        s_bind_1.m_ParamVec.ReserveParameters(1);
        s_bind_1.m_ParamVec.AddParameter(34);
        s_bind_1.m_pAdapter = (void*)&Script_ReadNamedValue_1408489B0;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Returns the name of the gamemode at the specified index in the current playlist";
        s_bind_2.m_pParamTypes = nullptr;
        s_bind_2.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndex";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = nullptr;
        s_bind_2.m_pszArgTypes = nullptr;
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_nReturnType = 34;
        s_bind_2.m_ParamVec.ReserveParameters(1);
        s_bind_2.m_ParamVec.AddParameter(5);
        s_bind_2.m_pAdapter = (void*)&SQ_Client4_gen_call_848940;
        Register_141058EA0(vm, &s_bind_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_ParamVec.m_Size = 0;
        s_bind_3.m_pszDescription = "Returns the name of the gamemode at the specified index in the specified playlist";
        s_bind_3.m_pParamTypes = nullptr;
        s_bind_3.m_pszScriptName = "GetPlaylistGamemodeByIndex";
        s_bind_3.m_nParamCount = 0;
        s_bind_3.m_pszFunction = "Client_GetPlaylistGamemodeByIndex";
        s_bind_3.m_bIsStatic = 0;
        s_bind_3.m_pszReturnType = nullptr;
        s_bind_3.m_pszArgTypes = nullptr;
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_nReturnType = 34;
        s_bind_3.m_ParamVec.ReserveParameters(2);
        s_bind_3.m_ParamVec.AddParameter(34);
        s_bind_3.m_ParamVec.AddParameter(5);
        s_bind_3.m_pAdapter = (void*)&SQ_Client4_gen_call_8488d0;
        Register_141058EA0(vm, &s_bind_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_ParamVec.m_Size = 0;
        s_bind_4.m_pszScriptName = "GetPlaylistGamemodeByIndexVar";
        s_bind_4.m_pszDescription = "";
        s_bind_4.m_pszFunction = "Client_GetPlaylistGamemodeByIndexVar";
        s_bind_4.m_pParamTypes = nullptr;
        s_bind_4.m_nParamCount = 0;
        s_bind_4.m_bIsStatic = 0;
        s_bind_4.m_pszReturnType = nullptr;
        s_bind_4.m_pszArgTypes = nullptr;
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_nReturnType = 34;
        s_bind_4.m_ParamVec.ReserveParameters(3);
        s_bind_4.m_ParamVec.AddParameter(34);
        s_bind_4.m_ParamVec.AddParameter(5);
        s_bind_4.m_ParamVec.AddParameter(34);
        s_bind_4.m_pAdapter = (void*)&Client_SQ_GetStringByKey_140848850;
        Register_141058EA0(vm, &s_bind_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszDescription = "";
        s_bind_5.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_ParamVec.m_Size = 0;
        s_bind_5.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexVar";
        s_bind_5.m_pParamTypes = nullptr;
        s_bind_5.m_nParamCount = 0;
        s_bind_5.m_bIsStatic = 0;
        s_bind_5.m_pszReturnType = nullptr;
        s_bind_5.m_pszArgTypes = nullptr;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_nReturnType = 34;
        s_bind_5.m_ParamVec.ReserveParameters(3);
        s_bind_5.m_ParamVec.AddParameter(5);
        s_bind_5.m_ParamVec.AddParameter(34);
        s_bind_5.m_ParamVec.AddParameter(6);
        s_bind_5.m_pAdapter = (void*)&ScriptGetGamemodeVar_1408487D0;
        Register_141058EA0(vm, &s_bind_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_ParamVec.m_Size = 0;
        s_bind_6.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the current playlist";
        s_bind_6.m_pParamTypes = nullptr;
        s_bind_6.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_nParamCount = 0;
        s_bind_6.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexMapsCount";
        s_bind_6.m_bIsStatic = 0;
        s_bind_6.m_pszReturnType = nullptr;
        s_bind_6.m_pszArgTypes = nullptr;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_nReturnType = 5;
        s_bind_6.m_ParamVec.ReserveParameters(1);
        s_bind_6.m_ParamVec.AddParameter(5);
        s_bind_6.m_pAdapter = (void*)&SQ_ReadIndexed_140848720;
        Register_141058EA0(vm, &s_bind_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_ParamVec.m_Size = 0;
        s_bind_7.m_pszDescription = "Returns the number of maps for the gamemode at the specified index in the specified playlist";
        s_bind_7.m_pParamTypes = nullptr;
        s_bind_7.m_pszScriptName = "GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_nParamCount = 0;
        s_bind_7.m_pszFunction = "Client_GetPlaylistGamemodeByIndexMapsCount";
        s_bind_7.m_bIsStatic = 0;
        s_bind_7.m_pszReturnType = nullptr;
        s_bind_7.m_pszArgTypes = nullptr;
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_nReturnType = 5;
        s_bind_7.m_ParamVec.ReserveParameters(2);
        s_bind_7.m_ParamVec.AddParameter(34);
        s_bind_7.m_ParamVec.AddParameter(5);
        s_bind_7.m_pAdapter = (void*)&SQ_ClientReadInt_848670;
        Register_141058EA0(vm, &s_bind_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_ParamVec.m_Size = 0;
        s_bind_8.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the current playlist";
        s_bind_8.m_pParamTypes = nullptr;
        s_bind_8.m_pszScriptName = "GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_nParamCount = 0;
        s_bind_8.m_pszFunction = "Client_GetCurrentPlaylistGamemodeByIndexMapByIndex";
        s_bind_8.m_bIsStatic = 0;
        s_bind_8.m_pszReturnType = nullptr;
        s_bind_8.m_pszArgTypes = nullptr;
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_nReturnType = 34;
        s_bind_8.m_ParamVec.ReserveParameters(2);
        s_bind_8.m_ParamVec.AddParameter(5);
        s_bind_8.m_ParamVec.AddParameter(5);
        s_bind_8.m_pAdapter = (void*)&SQ_Client4_gen_call_8485f0;
        Register_141058EA0(vm, &s_bind_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_ParamVec.m_Size = 0;
        s_bind_9.m_pszDescription = "Returns the name of the map at the specified gamemode and map indices in the specified playlist";
        s_bind_9.m_pParamTypes = nullptr;
        s_bind_9.m_pszScriptName = "GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_nParamCount = 0;
        s_bind_9.m_pszFunction = "Client_GetPlaylistGamemodeByIndexMapByIndex";
        s_bind_9.m_bIsStatic = 0;
        s_bind_9.m_pszReturnType = nullptr;
        s_bind_9.m_pszArgTypes = nullptr;
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_nReturnType = 34;
        s_bind_9.m_ParamVec.ReserveParameters(3);
        s_bind_9.m_ParamVec.AddParameter(34);
        s_bind_9.m_ParamVec.AddParameter(5);
        s_bind_9.m_ParamVec.AddParameter(5);
        s_bind_9.m_pAdapter = (void*)&SQ_Client4_gen_call_848560;
        Register_141058EA0(vm, &s_bind_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_ParamVec.m_Size = 0;
        s_bind_10.m_pszDescription = "Returns the total number of maps in current playlist";
        s_bind_10.m_pParamTypes = nullptr;
        s_bind_10.m_pszScriptName = "GetCurrentPlaylistMapsCount";
        s_bind_10.m_nParamCount = 0;
        s_bind_10.m_pszFunction = "Client_GetCurrentPlaylistMapsCount";
        s_bind_10.m_bIsStatic = 0;
        s_bind_10.m_pszReturnType = nullptr;
        s_bind_10.m_pszArgTypes = nullptr;
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_nReturnType = 5;
        s_bind_10.m_pAdapter = (void*)&SQ_ReadGlobal_1408484D0;
        Register_141058EA0(vm, &s_bind_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Returns the total number of maps in the specified playlist";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "GetPlaylistMapsCount";
        s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Client_GetPlaylistMapsCount";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_nReturnType = 5;
        s_bind_11.m_ParamVec.ReserveParameters(1);
        s_bind_11.m_ParamVec.AddParameter(34);
        s_bind_11.m_pAdapter = (void*)&Script_ReadNamedValue_140848430;
        Register_141058EA0(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_pszDescription = "";
        s_bind_12.m_pszScriptName = "IsPrivateMatch";
        s_bind_12.m_ParamVec.m_Size = 0;
        s_bind_12.m_pszFunction = "Client_IsPrivateMatch";
        s_bind_12.m_pParamTypes = nullptr;
        s_bind_12.m_nParamCount = 0;
        s_bind_12.m_bIsStatic = 0;
        s_bind_12.m_pszReturnType = nullptr;
        s_bind_12.m_pszArgTypes = nullptr;
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_nReturnType = 6;
        s_bind_12.m_pAdapter = (void*)&SQ_Client_if_bool0_8483d0;
        Register_141058EA0(vm, &s_bind_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "";
        s_bind_13.m_pszScriptName = "IsCoopMatch";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszFunction = "Client_IsCoopMatch";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 6;
        s_bind_13.m_pAdapter = (void*)&SQ_Client_if_bool0_848370;
        Register_141058EA0(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_pszDescription = "";
        s_bind_14.m_pszScriptName = "GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszFunction = "Client_GetLobbyTeamsShowAsBalanced";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_nReturnType = 6;
        s_bind_14.m_pAdapter = (void*)&SQ_ClientGlobal_bool0_848320;
        Register_141058EA0(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszDescription = "";
        s_bind_15.m_pszScriptName = "DevLobbyIsFrozen";
        s_bind_15.m_ParamVec.m_Size = 0;
        s_bind_15.m_pszFunction = "Client_DevLobbyIsFrozen";
        s_bind_15.m_pParamTypes = nullptr;
        s_bind_15.m_nParamCount = 0;
        s_bind_15.m_bIsStatic = 0;
        s_bind_15.m_pszReturnType = nullptr;
        s_bind_15.m_pszArgTypes = nullptr;
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_nReturnType = 6;
        s_bind_15.m_pAdapter = (void*)&ES1_7AD660;
        Register_141058EA0(vm, &s_bind_15, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_pszDescription = "";
        s_bind_16.m_pszScriptName = "GetGamemodeVarOrUseValue";
        s_bind_16.m_ParamVec.m_Size = 0;
        s_bind_16.m_pszFunction = "Client_GetGamemodeVarOrUseValue";
        s_bind_16.m_pParamTypes = nullptr;
        s_bind_16.m_nParamCount = 0;
        s_bind_16.m_bIsStatic = 0;
        s_bind_16.m_pszReturnType = nullptr;
        s_bind_16.m_pszArgTypes = nullptr;
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_nReturnType = 34;
        s_bind_16.m_ParamVec.ReserveParameters(3);
        s_bind_16.m_ParamVec.AddParameter(34);
        s_bind_16.m_ParamVec.AddParameter(34);
        s_bind_16.m_ParamVec.AddParameter(34);
        s_bind_16.m_pAdapter = (void*)&SQ_Client4_gen_call_8482b0;
        Register_141058EA0(vm, &s_bind_16, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_ParamVec.m_Size = 0;
        s_bind_17.m_pszDescription = "Returns the total number of playlists";
        s_bind_17.m_pParamTypes = nullptr;
        s_bind_17.m_pszScriptName = "GetPlaylistCount";
        s_bind_17.m_nParamCount = 0;
        s_bind_17.m_pszFunction = "Client_GetPlaylistCount";
        s_bind_17.m_bIsStatic = 0;
        s_bind_17.m_pszReturnType = nullptr;
        s_bind_17.m_pszArgTypes = nullptr;
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_nReturnType = 5;
        s_bind_17.m_pAdapter = (void*)&SQ_ReadGlobal_140848220;
        Register_141058EA0(vm, &s_bind_17, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_ParamVec.m_Size = 0;
        s_bind_18.m_pszDescription = "Gets the name of the playlist, by index";
        s_bind_18.m_pParamTypes = nullptr;
        s_bind_18.m_pszScriptName = "GetPlaylistName";
        s_bind_18.m_nParamCount = 0;
        s_bind_18.m_pszFunction = "Client_GetPlaylistName";
        s_bind_18.m_bIsStatic = 0;
        s_bind_18.m_pszReturnType = nullptr;
        s_bind_18.m_pszArgTypes = nullptr;
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_nReturnType = 42;
        s_bind_18.m_ParamVec.ReserveParameters(1);
        s_bind_18.m_ParamVec.AddParameter(5);
        s_bind_18.m_pAdapter = (void*)&Client_SQ_LookupString_1408481B0;
        Register_141058EA0(vm, &s_bind_18, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_ParamVec.m_Size = 0;
        s_bind_19.m_pszDescription = "Get the original value of a variable from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_19.m_pParamTypes = nullptr;
        s_bind_19.m_pszScriptName = "GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_nParamCount = 0;
        s_bind_19.m_pszFunction = "Client_GetPlaylistVarOrUseValueOriginal";
        s_bind_19.m_bIsStatic = 0;
        s_bind_19.m_pszReturnType = nullptr;
        s_bind_19.m_pszArgTypes = nullptr;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_nReturnType = 34;
        s_bind_19.m_ParamVec.ReserveParameters(3);
        s_bind_19.m_ParamVec.AddParameter(34);
        s_bind_19.m_ParamVec.AddParameter(34);
        s_bind_19.m_ParamVec.AddParameter(34);
        s_bind_19.m_pAdapter = (void*)&SQ_Client4_gen_call_848140;
        Register_141058EA0(vm, &s_bind_19, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_20;
        s_bind_20.m_ParamVec.m_Size = 0;
        s_bind_20.m_pszDescription = "Get the name of the current playlist";
        s_bind_20.m_pParamTypes = nullptr;
        s_bind_20.m_pszScriptName = "GetCurrentPlaylistName";
        s_bind_20.m_nParamCount = 0;
        s_bind_20.m_pszFunction = "Client_GetCurrentPlaylistName";
        s_bind_20.m_bIsStatic = 0;
        s_bind_20.m_pszReturnType = nullptr;
        s_bind_20.m_pszArgTypes = nullptr;
        s_bind_20.m_nFlags = 0;
        s_bind_20.m_nReturnType = 34;
        s_bind_20.m_pAdapter = (void*)&SQ_ClientGlobal_str0_8480e0;
        Register_141058EA0(vm, &s_bind_20, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_21;
        s_bind_21.m_ParamVec.m_Size = 0;
        s_bind_21.m_pszDescription = "Get the original value of a variable from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_21.m_pParamTypes = nullptr;
        s_bind_21.m_pszScriptName = "GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_nParamCount = 0;
        s_bind_21.m_pszFunction = "Client_GetCurrentPlaylistVarOrUseValueOriginal";
        s_bind_21.m_bIsStatic = 0;
        s_bind_21.m_pszReturnType = nullptr;
        s_bind_21.m_pszArgTypes = nullptr;
        s_bind_21.m_nFlags = 0;
        s_bind_21.m_nReturnType = 34;
        s_bind_21.m_ParamVec.ReserveParameters(2);
        s_bind_21.m_ParamVec.AddParameter(34);
        s_bind_21.m_ParamVec.AddParameter(34);
        s_bind_21.m_pAdapter = (void*)&SQ_Client4_gen_call_848070;
        Register_141058EA0(vm, &s_bind_21, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_22;
        s_bind_22.m_ParamVec.m_Size = 0;
        s_bind_22.m_pszDescription = "Get the value of a string from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_22.m_pParamTypes = nullptr;
        s_bind_22.m_pszScriptName = "GetPlaylistVarString";
        s_bind_22.m_nParamCount = 0;
        s_bind_22.m_pszFunction = "Client_GetPlaylistVarString";
        s_bind_22.m_bIsStatic = 0;
        s_bind_22.m_pszReturnType = nullptr;
        s_bind_22.m_pszArgTypes = nullptr;
        s_bind_22.m_nFlags = 0;
        s_bind_22.m_nReturnType = 34;
        s_bind_22.m_ParamVec.ReserveParameters(3);
        s_bind_22.m_ParamVec.AddParameter(34);
        s_bind_22.m_ParamVec.AddParameter(34);
        s_bind_22.m_ParamVec.AddParameter(34);
        s_bind_22.m_pAdapter = (void*)&SQ_Client4_gen_call_848000;
        Register_141058EA0(vm, &s_bind_22, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_23;
        s_bind_23.m_ParamVec.m_Size = 0;
        s_bind_23.m_pszDescription = "Get the value of a bool from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_23.m_pParamTypes = nullptr;
        s_bind_23.m_pszScriptName = "GetPlaylistVarBool";
        s_bind_23.m_nParamCount = 0;
        s_bind_23.m_pszFunction = "Client_GetPlaylistVarBool";
        s_bind_23.m_bIsStatic = 0;
        s_bind_23.m_pszReturnType = nullptr;
        s_bind_23.m_pszArgTypes = nullptr;
        s_bind_23.m_nFlags = 0;
        s_bind_23.m_nReturnType = 6;
        s_bind_23.m_ParamVec.ReserveParameters(3);
        s_bind_23.m_ParamVec.AddParameter(34);
        s_bind_23.m_ParamVec.AddParameter(34);
        s_bind_23.m_ParamVec.AddParameter(6);
        s_bind_23.m_pAdapter = (void*)&SQ_Vec2Bool_140847F90;
        Register_141058EA0(vm, &s_bind_23, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_24;
        s_bind_24.m_ParamVec.m_Size = 0;
        s_bind_24.m_pszDescription = "Get the value of an integer from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_24.m_pParamTypes = nullptr;
        s_bind_24.m_pszScriptName = "GetPlaylistVarInt";
        s_bind_24.m_nParamCount = 0;
        s_bind_24.m_pszFunction = "Client_GetPlaylistVarInt";
        s_bind_24.m_bIsStatic = 0;
        s_bind_24.m_pszReturnType = nullptr;
        s_bind_24.m_pszArgTypes = nullptr;
        s_bind_24.m_nFlags = 0;
        s_bind_24.m_nReturnType = 5;
        s_bind_24.m_ParamVec.ReserveParameters(3);
        s_bind_24.m_ParamVec.AddParameter(34);
        s_bind_24.m_ParamVec.AddParameter(34);
        s_bind_24.m_ParamVec.AddParameter(5);
        s_bind_24.m_pAdapter = (void*)&SQ_ClientReadInt_847ED0;
        Register_141058EA0(vm, &s_bind_24, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_25;
        s_bind_25.m_ParamVec.m_Size = 0;
        s_bind_25.m_pszDescription = "Get the value of a float from a playlist, and if it doesn't exist, use the value passed in";
        s_bind_25.m_pParamTypes = nullptr;
        s_bind_25.m_pszScriptName = "GetPlaylistVarFloat";
        s_bind_25.m_nParamCount = 0;
        s_bind_25.m_pszFunction = "Client_GetPlaylistVarFloat";
        s_bind_25.m_bIsStatic = 0;
        s_bind_25.m_pszReturnType = nullptr;
        s_bind_25.m_pszArgTypes = nullptr;
        s_bind_25.m_nFlags = 0;
        s_bind_25.m_nReturnType = 1;
        s_bind_25.m_ParamVec.ReserveParameters(3);
        s_bind_25.m_ParamVec.AddParameter(34);
        s_bind_25.m_ParamVec.AddParameter(34);
        s_bind_25.m_ParamVec.AddParameter(1);
        s_bind_25.m_pAdapter = (void*)&SQ_ClientReadFloat_847E10;
        Register_141058EA0(vm, &s_bind_25, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_26;
        s_bind_26.m_ParamVec.m_Size = 0;
        s_bind_26.m_pszDescription = "Get the value of a string from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_26.m_pParamTypes = nullptr;
        s_bind_26.m_pszScriptName = "GetCurrentPlaylistVarString";
        s_bind_26.m_nParamCount = 0;
        s_bind_26.m_pszFunction = "Client_GetCurrentPlaylistVarString";
        s_bind_26.m_bIsStatic = 0;
        s_bind_26.m_pszReturnType = nullptr;
        s_bind_26.m_pszArgTypes = nullptr;
        s_bind_26.m_nFlags = 0;
        s_bind_26.m_nReturnType = 34;
        s_bind_26.m_ParamVec.ReserveParameters(2);
        s_bind_26.m_ParamVec.AddParameter(34);
        s_bind_26.m_ParamVec.AddParameter(34);
        s_bind_26.m_pAdapter = (void*)&SQ_Client4_gen_call_847da0;
        Register_141058EA0(vm, &s_bind_26, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_27;
        s_bind_27.m_ParamVec.m_Size = 0;
        s_bind_27.m_pszDescription = "Get the value of a bool from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_27.m_pParamTypes = nullptr;
        s_bind_27.m_pszScriptName = "GetCurrentPlaylistVarBool";
        s_bind_27.m_nParamCount = 0;
        s_bind_27.m_pszFunction = "Client_GetCurrentPlaylistVarBool";
        s_bind_27.m_bIsStatic = 0;
        s_bind_27.m_pszReturnType = nullptr;
        s_bind_27.m_pszArgTypes = nullptr;
        s_bind_27.m_nFlags = 0;
        s_bind_27.m_nReturnType = 6;
        s_bind_27.m_ParamVec.ReserveParameters(2);
        s_bind_27.m_ParamVec.AddParameter(34);
        s_bind_27.m_ParamVec.AddParameter(6);
        s_bind_27.m_pAdapter = (void*)&ES1_847D40;
        Register_141058EA0(vm, &s_bind_27, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_28;
        s_bind_28.m_ParamVec.m_Size = 0;
        s_bind_28.m_pszDescription = "Get the value of an integer from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_28.m_pParamTypes = nullptr;
        s_bind_28.m_pszScriptName = "GetCurrentPlaylistVarInt";
        s_bind_28.m_nParamCount = 0;
        s_bind_28.m_pszFunction = "Client_GetCurrentPlaylistVarInt";
        s_bind_28.m_bIsStatic = 0;
        s_bind_28.m_pszReturnType = nullptr;
        s_bind_28.m_pszArgTypes = nullptr;
        s_bind_28.m_nFlags = 0;
        s_bind_28.m_nReturnType = 5;
        s_bind_28.m_ParamVec.ReserveParameters(2);
        s_bind_28.m_ParamVec.AddParameter(34);
        s_bind_28.m_ParamVec.AddParameter(5);
        s_bind_28.m_pAdapter = (void*)&SQ_ClientReadInt_847C90;
        Register_141058EA0(vm, &s_bind_28, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_29;
        s_bind_29.m_ParamVec.m_Size = 0;
        s_bind_29.m_pszDescription = "Get the value of a float from the current playlist, and if it doesn't exist, use the value passed in";
        s_bind_29.m_pParamTypes = nullptr;
        s_bind_29.m_pszScriptName = "GetCurrentPlaylistVarFloat";
        s_bind_29.m_nParamCount = 0;
        s_bind_29.m_pszFunction = "Client_GetCurrentPlaylistVarFloat";
        s_bind_29.m_bIsStatic = 0;
        s_bind_29.m_pszReturnType = nullptr;
        s_bind_29.m_pszArgTypes = nullptr;
        s_bind_29.m_nFlags = 0;
        s_bind_29.m_nReturnType = 1;
        s_bind_29.m_ParamVec.ReserveParameters(2);
        s_bind_29.m_ParamVec.AddParameter(34);
        s_bind_29.m_ParamVec.AddParameter(1);
        s_bind_29.m_pAdapter = (void*)&SQ_ClientReadFloat_847BD0;
        Register_141058EA0(vm, &s_bind_29, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_30;
        s_bind_30.m_ParamVec.m_Size = 0;
        s_bind_30.m_pszDescription = "Gets the max players for the specified playlist";
        s_bind_30.m_pParamTypes = nullptr;
        s_bind_30.m_pszScriptName = "GetMaxPlayersForPlaylistName";
        s_bind_30.m_nParamCount = 0;
        s_bind_30.m_pszFunction = "Client_GetMaxPlayersForPlaylistName";
        s_bind_30.m_bIsStatic = 0;
        s_bind_30.m_pszReturnType = nullptr;
        s_bind_30.m_pszArgTypes = nullptr;
        s_bind_30.m_nFlags = 0;
        s_bind_30.m_nReturnType = 5;
        s_bind_30.m_ParamVec.ReserveParameters(1);
        s_bind_30.m_ParamVec.AddParameter(34);
        s_bind_30.m_pAdapter = (void*)&SQ_ClientReadInt_847B20;
        Register_141058EA0(vm, &s_bind_30, 0, false, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_31;
        s_bind_31.m_ParamVec.m_Size = 0;
        s_bind_31.m_pszDescription = "Gets the max teams for the specified playlist";
        s_bind_31.m_pParamTypes = nullptr;
        s_bind_31.m_pszScriptName = "GetMaxTeamsForPlaylistName";
        s_bind_31.m_nParamCount = 0;
        s_bind_31.m_pszFunction = "Client_GetMaxTeamsForPlaylistName";
        s_bind_31.m_bIsStatic = 0;
        s_bind_31.m_pszReturnType = nullptr;
        s_bind_31.m_pszArgTypes = nullptr;
        s_bind_31.m_nFlags = 0;
        s_bind_31.m_nReturnType = 5;
        s_bind_31.m_ParamVec.ReserveParameters(1);
        s_bind_31.m_ParamVec.AddParameter(34);
        s_bind_31.m_pAdapter = (void*)&SQ_ClientReadInt_847A70;
        Register_141058EA0(vm, &s_bind_31, 0, false, false);
    }
}

// @decomp va=0x1408ba710 symbol=RegisterClientSharedScriptFuncs_1408BA710 status=cleaned name=RegisterClientSharedScriptFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientSharedScriptFuncs_1408BA710(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszScriptName = "AABBIntersectsAABB";
        s_bind_0.m_pszDescription = "Check if two OBBs intersect";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_pszFunction = "Client_ScriptAABBIntersectsAABB";
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_ParamVec.ReserveParameters(7);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(3);
        s_bind_0.m_ParamVec.AddParameter(1);
        s_bind_0.m_pAdapter = (void*)&SQ_Client4_gen_call_8fa340;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_pszDescription = "Check if two OBBs intersect";
        s_bind_1.m_pszScriptName = "OBBIntersectsOBB";
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszFunction = "Client_ScriptOBBIntersectsOBB";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_pszReturnType = nullptr;
        s_bind_1.m_pszArgTypes = nullptr;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 6;
        s_bind_1.m_ParamVec.ReserveParameters(9);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(1);
        s_bind_1.m_pAdapter = (void*)&SqPushCall8b6f00;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_2;
        s_bind_2.m_ParamVec.m_Size = 0;
        s_bind_2.m_pszDescription = "Do multiple LOS checks, early out if any return true. Runs on multiple threads";
        s_bind_2.m_nParamCount = 0;
        s_bind_2.m_pParamTypes = "....ii";
        s_bind_2.m_bIsStatic = 0;
        s_bind_2.m_pszReturnType = "bool";
        s_bind_2.m_nReturnType = 6;
        s_bind_2.m_pszArgTypes = "starts array, ends array, ent ignoreEntity, TRACE_MASK_* mask, TRACE_COLLISION_GROUP_* group";
        s_bind_2.m_nFlags = 0;
        s_bind_2.m_pszScriptName = "TraceLOSMultiple";
        s_bind_2.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLOSMultiple )";
        s_bind_2.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed4e0;
        Register_141058EA0(vm, &s_bind_2, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_3;
        s_bind_3.m_b28 = 0;
        s_bind_3.m_pszDescription = "Does a trace and returns struct of result values.";
        s_bind_3.m_pszReturnType = "TraceResults";
        s_bind_3.m_pszScriptName = "TraceLine";
        s_bind_3.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_3.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLine )";
        s_bind_3.m_nFlags = 0;
        s_bind_3.m_pAdapter = (void*)&SQ_Client_8ed520;
        Register_141058EA0(vm, &s_bind_3, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_4;
        s_bind_4.m_pszReturnType = "TraceResults";
        s_bind_4.m_pszDescription = "Does a high-detail (per poly on static models) trace and returns struct of result values.";
        s_bind_4.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_4.m_pszScriptName = "TraceLineHighDetail";
        s_bind_4.m_b28 = 0;
        s_bind_4.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineHighDetail )";
        s_bind_4.m_nFlags = 0;
        s_bind_4.m_pAdapter = (void*)&SQ_Client_8ed560;
        Register_141058EA0(vm, &s_bind_4, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_5;
        s_bind_5.m_pszReturnType = "TraceResults";
        s_bind_5.m_pszScriptName = "TraceHull";
        s_bind_5.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        s_bind_5.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHull )";
        s_bind_5.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        s_bind_5.m_b28 = 0;
        s_bind_5.m_nFlags = 0;
        s_bind_5.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed5a0;
        Register_141058EA0(vm, &s_bind_5, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_6;
        s_bind_6.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        s_bind_6.m_pszScriptName = "TraceHullEntsOnly";
        s_bind_6.m_pszReturnType = "TraceResults";
        s_bind_6.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullEntsOnly )";
        s_bind_6.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        s_bind_6.m_b28 = 0;
        s_bind_6.m_nFlags = 0;
        s_bind_6.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed5e0;
        Register_141058EA0(vm, &s_bind_6, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_7;
        s_bind_7.m_pszReturnType = "TraceResults";
        s_bind_7.m_pszDescription = "Does a trace and returns table of result values.";
        s_bind_7.m_b28 = 0;
        s_bind_7.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0";
        s_bind_7.m_nFlags = 0;
        s_bind_7.m_pszScriptName = "TraceLineNoEnts";
        s_bind_7.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineNoEnts )";
        s_bind_7.m_pAdapter = (void*)&Script_TraceWorld_1408ED620;
        Register_141058EA0(vm, &s_bind_7, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_8;
        s_bind_8.m_pszReturnType = "TraceResults";
        s_bind_8.m_pszDescription = "Does a trace for the ping using the given trace mask and collision group none. Team is for friendly team checks that the ping ignores.";
        s_bind_8.m_b28 = 0;
        s_bind_8.m_pszArgTypes = "entity player, float traceDist, int traceMask, int collGroup";
        s_bind_8.m_nFlags = 0;
        s_bind_8.m_pszScriptName = "PingTraceForPlayer";
        s_bind_8.m_pszFunction = "SHARED_SCRIPT( ScriptPingTraceForPlayer )";
        s_bind_8.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed740;
        Register_141058EA0(vm, &s_bind_8, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_9;
        s_bind_9.m_b28 = 0;
        s_bind_9.m_pszArgTypes = "vector startPos, vector endPos, entity ignore, entity tracingEntity = null";
        s_bind_9.m_pszDescription = "";
        s_bind_9.m_pszScriptName = "TraceLineSimple";
        s_bind_9.m_pszReturnType = "float";
        s_bind_9.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineSimple )";
        s_bind_9.m_nFlags = 0;
        s_bind_9.m_pAdapter = (void*)&Script_TraceFraction_1408ED780;
        Register_141058EA0(vm, &s_bind_9, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_10;
        s_bind_10.m_pszDescription = "";
        s_bind_10.m_pszArgTypes = "vector startPos, vector endPos, vector hullMin, vector hullMax, entity ignore, entity tracingEntity = null";
        s_bind_10.m_pszReturnType = "float";
        s_bind_10.m_pszScriptName = "TraceHullSimple";
        s_bind_10.m_b28 = 0;
        s_bind_10.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullSimple )";
        s_bind_10.m_nFlags = 0;
        s_bind_10.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed950;
        Register_141058EA0(vm, &s_bind_10, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_11;
        s_bind_11.m_ParamVec.m_Size = 0;
        s_bind_11.m_pszDescription = "Enable/Disable coordinate check on trace start/end positions";
        s_bind_11.m_pParamTypes = nullptr;
        s_bind_11.m_pszScriptName = "DoTraceCoordCheck";
        *(u64*)&s_bind_11.m_nParamCount = 0;
        s_bind_11.m_pszFunction = "Client_ScriptDoTraceCoordCheck";
        s_bind_11.m_bIsStatic = 0;
        s_bind_11.m_pszReturnType = nullptr;
        s_bind_11.m_pszArgTypes = nullptr;
        s_bind_11.m_nFlags = 0;
        s_bind_11.m_ParamVec.ReserveParameters(1);
        s_bind_11.m_ParamVec.AddParameter(6);
        s_bind_11.m_pAdapter = (void*)&H1_7AEC60;
        Register_141058EA0(vm, &s_bind_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_12;
        s_bind_12.m_b28 = 0;
        s_bind_12.m_pszDescription = "Does a trace a returns all ents along a line";
        s_bind_12.m_nFlags = 0;
        s_bind_12.m_pszReturnType = "array< entity >";
        s_bind_12.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        s_bind_12.m_pszScriptName = "TraceGetEntsAlongLine";
        s_bind_12.m_pszFunction = "SHARED_SCRIPT( ScriptTraceGetEntsAlongLine )";
        s_bind_12.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed990;
        Register_141058EA0(vm, &s_bind_12, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_13;
        s_bind_13.m_pszDescription = "";
        s_bind_13.m_pszScriptName = "CheckPassThroughDir";
        s_bind_13.m_ParamVec.m_Size = 0;
        s_bind_13.m_pszFunction = "Client_Script_CheckPassThroughDir";
        s_bind_13.m_pParamTypes = nullptr;
        s_bind_13.m_nParamCount = 0;
        s_bind_13.m_bIsStatic = 0;
        s_bind_13.m_pszReturnType = nullptr;
        s_bind_13.m_pszArgTypes = nullptr;
        s_bind_13.m_nFlags = 0;
        s_bind_13.m_nReturnType = 6;
        s_bind_13.m_ParamVec.ReserveParameters(3);
        s_bind_13.m_ParamVec.AddParameter(13);
        s_bind_13.m_ParamVec.AddParameter(3);
        s_bind_13.m_ParamVec.AddParameter(3);
        s_bind_13.m_pAdapter = (void*)&ScriptTestSegment_1408FA200;
        Register_141058EA0(vm, &s_bind_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_14;
        s_bind_14.m_ParamVec.m_Size = 0;
        s_bind_14.m_pszDescription = "Check if point is in front of line defined by point and direction";
        s_bind_14.m_pParamTypes = nullptr;
        s_bind_14.m_pszScriptName = "IsPointInFrontofLine";
        s_bind_14.m_nParamCount = 0;
        s_bind_14.m_pszFunction = "Client_IsPointInFrontofLine";
        s_bind_14.m_bIsStatic = 0;
        s_bind_14.m_pszReturnType = nullptr;
        s_bind_14.m_pszArgTypes = nullptr;
        s_bind_14.m_nFlags = 0;
        s_bind_14.m_nReturnType = 6;
        s_bind_14.m_ParamVec.ReserveParameters(3);
        s_bind_14.m_ParamVec.AddParameter(3);
        s_bind_14.m_ParamVec.AddParameter(3);
        s_bind_14.m_ParamVec.AddParameter(3);
        s_bind_14.m_pAdapter = (void*)&SQN_8FA170;
        Register_141058EA0(vm, &s_bind_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_15;
        s_bind_15.m_pszReturnType = "float";
        s_bind_15.m_pszDescription = "Gets the distance in units of point p along path points";
        s_bind_15.m_b28 = 0;
        s_bind_15.m_pszArgTypes = "array< vector > points, vector pos";
        s_bind_15.m_nFlags = 0;
        s_bind_15.m_pszScriptName = "GetDistanceAlongPath";
        s_bind_15.m_pszFunction = "SHARED_SCRIPT( ScriptGetDistanceAlongPath )";
        s_bind_15.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8ed9d0;
        Register_141058EA0(vm, &s_bind_15, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_16;
        s_bind_16.m_b28 = 0;
        s_bind_16.m_pszDescription = "Returns a position that is the specified distance along path points";
        s_bind_16.m_nFlags = 0;
        s_bind_16.m_pszReturnType = "vector";
        s_bind_16.m_pszArgTypes = "array< vector > points, float dist";
        s_bind_16.m_pszScriptName = "GetPointAtDistanceAlongPath";
        s_bind_16.m_pszFunction = "SHARED_SCRIPT( ScriptGetPointAtDistanceAlongPath )";
        s_bind_16.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8eda10;
        Register_141058EA0(vm, &s_bind_16, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_17;
        s_bind_17.m_pszReturnType = "float";
        s_bind_17.m_pszDescription = "Returns the total length between path points";
        s_bind_17.m_b28 = 0;
        s_bind_17.m_pszArgTypes = "array< vector > points";
        s_bind_17.m_nFlags = 0;
        s_bind_17.m_pszScriptName = "GetPathLength";
        s_bind_17.m_pszFunction = "SHARED_SCRIPT( ScriptGetPathLength )";
        s_bind_17.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8eda50;
        Register_141058EA0(vm, &s_bind_17, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_18;
        s_bind_18.m_b28 = 0;
        s_bind_18.m_pszScriptName = "DeferredTraceLine";
        s_bind_18.m_pszFunction = "DeferredTraceLine";
        s_bind_18.m_pszDescription = "Requests a deferred trace and returns a deferred trace context";
        s_bind_18.m_pszReturnType = "var";
        s_bind_18.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_18.m_nFlags = 0;
        s_bind_18.m_pAdapter = (void*)&EntityNode_UpdateAndRemove_1408EDA90;
        Register_141058EA0(vm, &s_bind_18, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_19;
        s_bind_19.m_pszReturnType = "var";
        s_bind_19.m_pszDescription = "Requests a high detail deferred trace and returns a deferred trace context";
        s_bind_19.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_19.m_pszScriptName = "DeferredTraceLineHighDetail";
        s_bind_19.m_pszFunction = "DeferredTraceLineHighDetail";
        s_bind_19.m_b28 = 0;
        s_bind_19.m_nFlags = 0;
        s_bind_19.m_pAdapter = (void*)&Sq_PushPairAndCheck_1408EDAD0;
        Register_141058EA0(vm, &s_bind_19, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_20;
        s_bind_20.m_pszReturnType = "var";
        s_bind_20.m_pszDescription = "Requests a simple deferred trace and returns a deferred trace context";
        s_bind_20.m_b28 = 0;
        s_bind_20.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEnt = null";
        s_bind_20.m_nFlags = 0;
        s_bind_20.m_pszScriptName = "DeferredTraceLineSimple";
        s_bind_20.m_pszFunction = "DeferredTraceLineSimple";
        s_bind_20.m_pAdapter = (void*)&Adapter_DeferredTraceLineSimple_1408EDB10;
        Register_141058EA0(vm, &s_bind_20, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_21;
        s_bind_21.m_pszDescription = "Requests a deferred trace and returns a deferred trace context";
        s_bind_21.m_pszArgTypes = "vector startPos, vector endPos, vector mins, vector maxs, var ignoreEnt = null, int traceMask = 0, int collisionGroup = 0";
        s_bind_21.m_pszReturnType = "var";
        s_bind_21.m_pszScriptName = "DeferredTraceHull";
        s_bind_21.m_pszFunction = "DeferredTraceHull";
        s_bind_21.m_b28 = 0;
        s_bind_21.m_nFlags = 0;
        s_bind_21.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edc20;
        Register_141058EA0(vm, &s_bind_21, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_22;
        s_bind_22.m_b28 = 0;
        s_bind_22.m_pszDescription = "Immediately returns whether the trace is complete for the given deferred trace context (always FALSE when passed NULL.)";
        s_bind_22.m_pszArgTypes = "var deferredTrace";
        s_bind_22.m_pszReturnType = "bool";
        s_bind_22.m_nFlags = 0;
        s_bind_22.m_pszScriptName = "IsDeferredTraceFinished";
        s_bind_22.m_pszFunction = "IsDeferredTraceFinished";
        s_bind_22.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edc60;
        Register_141058EA0(vm, &s_bind_22, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_23;
        s_bind_23.m_pszReturnType = "float";
        s_bind_23.m_pszDescription = "Finished a trace synchronously and returns the fraction of a given deferred trace context";
        s_bind_23.m_pszArgTypes = "var deferredTrace";
        s_bind_23.m_pszScriptName = "GetDeferredTraceResultFraction";
        s_bind_23.m_pszFunction = "GetDeferredTraceResultFraction";
        s_bind_23.m_b28 = 0;
        s_bind_23.m_nFlags = 0;
        s_bind_23.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edca0;
        Register_141058EA0(vm, &s_bind_23, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_24;
        s_bind_24.m_pszReturnType = "TraceResults";
        s_bind_24.m_pszDescription = "Finishes a trace if necessary, and returns the struct of result values for a given deferred trace context";
        s_bind_24.m_pszArgTypes = "var deferredTrace";
        s_bind_24.m_pszScriptName = "GetDeferredTraceResult";
        s_bind_24.m_pszFunction = "GetDeferredTraceResult";
        s_bind_24.m_b28 = 0;
        s_bind_24.m_nFlags = 0;
        s_bind_24.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edce0;
        Register_141058EA0(vm, &s_bind_24, 0, true, false);
    }
    {
        static ScriptFuncBinding s_bind_25;
        s_bind_25.m_b28 = 0;
        s_bind_25.m_pszDescription = "Returns an array of entities that are inside of a cone and visible to the apex";
        s_bind_25.m_nFlags = 0;
        s_bind_25.m_pszReturnType = "array< VisibleEntityInCone >";
        s_bind_25.m_pszArgTypes = "vector coneApex, vector coneAxis, float coneHeight, float coneAngleToAxis, array< entity > ignoredEntities, int traceMask, int flags, entity antilagPlayer, entity weapon = null";
        s_bind_25.m_pszScriptName = "FindVisibleEntitiesInCone";
        s_bind_25.m_pszFunction = "SHARED_SCRIPT( FindVisibleEntitiesInCone_Script )";
        s_bind_25.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edd20;
        Register_141058EA0(vm, &s_bind_25, 0, true, false);
    }
    {
        static ScriptFuncBindingDyn s_bind_26;
        s_bind_26.m_b28 = 0;
        s_bind_26.m_pszDescription = "Check for vortexSphere collisions between two points";
        s_bind_26.m_nFlags = 0;
        s_bind_26.m_pszReturnType = "VortexBulletHit ornull";
        s_bind_26.m_pszArgTypes = "entity attacker, vector startPos, vector endPos";
        s_bind_26.m_pszScriptName = "VortexBulletHitCheck";
        s_bind_26.m_pszFunction = "SHARED_SCRIPT( ScriptVortexBulletHitCheck )";
        s_bind_26.m_pAdapter = (void*)&SQ_ClientGlobal_vm_call_8edd60;
        Register_141058EA0(vm, &s_bind_26, 0, true, false);
    }
}
} // namespace ClientStaticScriptRegB

namespace ClientStaticScriptRegC
{
using namespace ClientScriptRegistration;

extern "C"
{
    extern void* g_W11RegStaticC_VM_14D4D9700;
    void ES1_7AD660();
    void SqFindEntityByVec();
    void ClientAdapter_Unused_1408FE670();
}

// @decomp va=0x140893c30 symbol=RegisterClientScriptFuncs_140893C30 status=cleaned name=RegisterClientScriptFuncs_893C30 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterClientScriptFuncs_140893C30(void* vm)
{
    {
        static ScriptFuncBinding s_bind_0;
        s_bind_0.m_nReturnType = 6;
        s_bind_0.m_ParamVec.m_Size = 0;
        s_bind_0.m_pszDescription = "";
        s_bind_0.m_pParamTypes = nullptr;
        s_bind_0.m_pszScriptName = "ScriptMover_UseNewTrain";
        s_bind_0.m_nParamCount = 0;
        s_bind_0.m_pszFunction = "ScriptMover_UseNewTrain_Client";
        s_bind_0.m_bIsStatic = 0;
        s_bind_0.m_pszReturnType = nullptr;
        s_bind_0.m_pszArgTypes = nullptr;
        s_bind_0.m_nFlags = 0;
        s_bind_0.m_pAdapter = (void*)&ES1_7AD660;
        Register_141058EA0(vm, &s_bind_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_bind_1;
        s_bind_1.m_ParamVec.m_Size = 0;
        s_bind_1.m_pszDescription = "Spawns a client-side script-mover entity.";
        s_bind_1.m_pParamTypes = nullptr;
        s_bind_1.m_pszReturnType = "entity";
        s_bind_1.m_nParamCount = 0;
        s_bind_1.m_pszArgTypes = "asset modelName, vector pos, vector angles";
        s_bind_1.m_pszScriptName = "CreateClientsideScriptMover";
        s_bind_1.m_pszFunction = "Script_CreateClientsideScriptMover";
        s_bind_1.m_bIsStatic = 0;
        s_bind_1.m_nFlags = 0;
        s_bind_1.m_nReturnType = 13;
        s_bind_1.m_ParamVec.ReserveParameters(3);
        s_bind_1.m_ParamVec.AddParameter(34);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_ParamVec.AddParameter(3);
        s_bind_1.m_pAdapter = (void*)&SqFindEntityByVec;
        Register_141058EA0(vm, &s_bind_1, 0, false, false);
    }
}
} // namespace ClientStaticScriptRegC
