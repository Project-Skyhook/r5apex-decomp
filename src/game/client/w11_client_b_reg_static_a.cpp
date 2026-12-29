// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"
#include <emmintrin.h>

namespace ClientStaticScriptRegA
{
struct ParamVec
{
    int* m_pMemory;
    s64  m_nCapacity;
    s64  m_nGrowSize;
    s32  m_Size;
    s32  m_pad;

    FORCEINLINE void SetCount(int n) { m_nGrowSize = 1; Reserve(n); }
    void Reserve(int n);
    void Grow(s64 num);
    FORCEINLINE void AddToTail(int v)
    {
        int elem = m_Size;
        s64 num = (s64)(elem + 1) - m_nCapacity;
        if (num > 0) Grow(num);
        m_Size++;
        m_pMemory[elem] = v;
    }
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60

    FORCEINLINE ScriptFuncBinding() : m_pszFunction(nullptr), m_pszDescription(nullptr),
        m_pszReturnType(nullptr), m_pszArgTypes(nullptr), m_b28(1), m_bIsStatic(0),
        m_nFlags(0), m_pParamTypes(nullptr), m_nParamCount(0), m_nReturnType(0x21)
    {
        m_ParamVec.m_pMemory = nullptr;
        m_ParamVec.m_nCapacity = 0;
        m_ParamVec.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
    }
    ~ScriptFuncBinding();
};

struct alignas(16) ScriptFuncBindingDyn : ScriptFuncBinding
{
    ScriptFuncBindingDyn();
    ~ScriptFuncBindingDyn();
};

} // namespace ClientStaticScriptRegA

using namespace ClientStaticScriptRegA;

extern "C"
{
    extern void* g_W11RegStatus_VM_14D4151F0;
    extern void* g_W11RegStatus_VM_14D4D9700;
    void UtlMem_Init(ParamVec* v, int nGrow, s64 nInit);
    void ScriptVec_Reserve(ParamVec* v, int n);
    void ScriptVec_Grow(ParamVec* v, s64 num);
    void Script_RegisterFunc(void* vm, void* b, u32 r8, bool r9, bool bFlag);
    void Adapter_ClientIsPreCaching();
    void Adapter_SetLevelNameForLoading();
    void Adapter_PreCacheLevelDuringVideo();
    void Adapter_ClientPreCacheLevel();
    void Adapter_VPKNotifyFile();
    void Adapter_Origin_ShowInviteFriendsDialog();
    void Adapter_Origin_IsOverlayAvailable();
    void Adapter_Origin_IsJoinable();
    void Adapter_Origin_IsReady();
    void Adapter_Origin_IsOnline();
    void Adapter_Origin_IsUpToDate();
    void Adapter_Origin_IsEnabled();
    void Adapter_DoInviteToBeFriend();
    void Adapter_DoInviteToParty();
    void Adapter_GetTotalPendingPlayersLoading();
    void Adapter_GetTotalPendingPlayersConnecting();
    void Adapter_GetTotalPendingPlayersReserved();
    void Adapter_GetTeamPendingPlayersLoading();
    void Adapter_GetTeamPendingPlayersConnecting();
    void Adapter_GetTeamPendingPlayersReserved();
    void Adapter_IsPartyMember();
    void Adapter_AmIPartyLeader();
    void Adapter_GetLobbyType();
    void Adapter_HasNonFullyInstalledAssetsLoaded();
    void Adapter_GetGameFullyInstalledProgress();
    void Adapter_IsGamePartiallyInstalled();
    void Adapter_IsGameFullyInstalled();
    void Adapter_SetMatchmakingPlaylist();
    void Adapter_AreWeMatchmaking();
    void Adapter_CancelMatchmaking();
    void Adapter_StopMatchmaking();
    void Adapter_StartMatchmaking();
    void Adapter_Dev_DamageDef_GetSettingByKeyField();
    void Adapter_DamageDef_GetDeathProtection();
    void Adapter_DamageDef_GetObituary();
    void Adapter_DamageDef_GetName();
    void Adapter_DamageDef_GetCount();
    void Adapter_StatusEffect_RegisterDisabledCallback();
    void Adapter_StatusEffect_RegisterEnabledCallback();
    void Adapter_StatusEffect_GetTimeRemaining_IgnorePaused();
    void Adapter_StatusEffect_GetSeverity_IgnorePaused();
    void Adapter_StatusEffect_IsPaused();
    void Adapter_StatusEffect_SetPauseStateForAllOfType();
    void Adapter_StatusEffect_SetPauseState();
    void Adapter_StatusEffect_SetDuration();
    void Adapter_StatusEffect_GetAllSeverity();
    void Adapter_StatusEffect_GetTimeRemaining();
    void Adapter_StatusEffect_GetSeverity();
    void Adapter_StatusEffect_StopAll();
    void Adapter_StatusEffect_StopAllOfType();
    void Adapter_StatusEffect_Stop();
    void Adapter_StatusEffect_AddEndless();
    void Adapter_StatusEffect_AddTimed();
    void Adapter_Skydive_CalculateVelocity();
    void Adapter_Skydive_UpdatePoseParameters();
    void Adapter_Skydive_UpdatePoseParameterTargets();
    void Adapter_Skydive_CalculateStrafeAngle();
    void Adapter_Skydive_CalculateSpeed();
    void Adapter_Skydive_CalculateYaw();
    void Adapter_Skydive_CalculatePitch();
}

void ParamVec::Reserve(int n) { ScriptVec_Reserve(this, n); }
void ParamVec::Grow(s64 num) { ScriptVec_Grow(this, num); }

ScriptFuncBindingDyn::ScriptFuncBindingDyn()
{
    UtlMem_Init(&m_ParamVec, 0, 0);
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
        s_bind_0.m_ParamVec.SetCount(5);
        s_bind_0.m_ParamVec.AddToTail(13);
        s_bind_0.m_ParamVec.AddToTail(5);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_pAdapter = (void*)&Adapter_StatusEffect_AddTimed;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_ParamVec.SetCount(3);
        s_bind_1.m_ParamVec.AddToTail(13);
        s_bind_1.m_ParamVec.AddToTail(5);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_pAdapter = (void*)&Adapter_StatusEffect_AddEndless;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_ParamVec.SetCount(2);
        s_bind_2.m_ParamVec.AddToTail(13);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&Adapter_StatusEffect_Stop;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_ParamVec.SetCount(2);
        s_bind_3.m_ParamVec.AddToTail(13);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&Adapter_StatusEffect_StopAllOfType;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(1);
        s_bind_4.m_ParamVec.AddToTail(13);
        s_bind_4.m_pAdapter = (void*)&Adapter_StatusEffect_StopAll;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_5.m_ParamVec.SetCount(2);
        s_bind_5.m_ParamVec.AddToTail(13);
        s_bind_5.m_ParamVec.AddToTail(5);
        s_bind_5.m_pAdapter = (void*)&Adapter_StatusEffect_GetSeverity;
        Script_RegisterFunc(vm, &s_bind_5, 0, false, false);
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
        s_bind_6.m_ParamVec.SetCount(2);
        s_bind_6.m_ParamVec.AddToTail(13);
        s_bind_6.m_ParamVec.AddToTail(5);
        s_bind_6.m_pAdapter = (void*)&Adapter_StatusEffect_GetTimeRemaining;
        Script_RegisterFunc(vm, &s_bind_6, 0, false, false);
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
        s_bind_7.m_ParamVec.SetCount(1);
        s_bind_7.m_ParamVec.AddToTail(13);
        s_bind_7.m_pAdapter = (void*)&Adapter_StatusEffect_GetAllSeverity;
        Script_RegisterFunc(vm, &s_bind_7, 0, false, false);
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
        s_bind_8.m_ParamVec.SetCount(3);
        s_bind_8.m_ParamVec.AddToTail(13);
        s_bind_8.m_ParamVec.AddToTail(5);
        s_bind_8.m_ParamVec.AddToTail(1);
        s_bind_8.m_pAdapter = (void*)&Adapter_StatusEffect_SetDuration;
        Script_RegisterFunc(vm, &s_bind_8, 0, false, false);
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
        s_bind_9.m_ParamVec.SetCount(3);
        s_bind_9.m_ParamVec.AddToTail(13);
        s_bind_9.m_ParamVec.AddToTail(5);
        s_bind_9.m_ParamVec.AddToTail(6);
        s_bind_9.m_pAdapter = (void*)&Adapter_StatusEffect_SetPauseState;
        Script_RegisterFunc(vm, &s_bind_9, 0, false, false);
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
        s_bind_10.m_ParamVec.SetCount(3);
        s_bind_10.m_ParamVec.AddToTail(13);
        s_bind_10.m_ParamVec.AddToTail(5);
        s_bind_10.m_ParamVec.AddToTail(6);
        s_bind_10.m_pAdapter = (void*)&Adapter_StatusEffect_SetPauseStateForAllOfType;
        Script_RegisterFunc(vm, &s_bind_10, 0, false, false);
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
        s_bind_11.m_ParamVec.SetCount(2);
        s_bind_11.m_ParamVec.AddToTail(13);
        s_bind_11.m_ParamVec.AddToTail(5);
        s_bind_11.m_pAdapter = (void*)&Adapter_StatusEffect_IsPaused;
        Script_RegisterFunc(vm, &s_bind_11, 0, false, false);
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
        s_bind_12.m_ParamVec.SetCount(2);
        s_bind_12.m_ParamVec.AddToTail(13);
        s_bind_12.m_ParamVec.AddToTail(5);
        s_bind_12.m_pAdapter = (void*)&Adapter_StatusEffect_GetSeverity_IgnorePaused;
        Script_RegisterFunc(vm, &s_bind_12, 0, false, false);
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
        s_bind_13.m_ParamVec.SetCount(2);
        s_bind_13.m_ParamVec.AddToTail(13);
        s_bind_13.m_ParamVec.AddToTail(5);
        s_bind_13.m_pAdapter = (void*)&Adapter_StatusEffect_GetTimeRemaining_IgnorePaused;
        Script_RegisterFunc(vm, &s_bind_13, 0, false, false);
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
        s_bind_14.m_ParamVec.SetCount(2);
        s_bind_14.m_ParamVec.AddToTail(5);
        s_bind_14.m_ParamVec.AddToTail(35);
        s_bind_14.m_pAdapter = (void*)&Adapter_StatusEffect_RegisterEnabledCallback;
        Script_RegisterFunc(vm, &s_bind_14, 0, false, false);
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
        s_bind_15.m_ParamVec.SetCount(2);
        s_bind_15.m_ParamVec.AddToTail(5);
        s_bind_15.m_ParamVec.AddToTail(35);
        s_bind_15.m_pAdapter = (void*)&Adapter_StatusEffect_RegisterDisabledCallback;
        Script_RegisterFunc(vm, &s_bind_15, 0, false, false);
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
        s_bind_0.m_ParamVec.SetCount(4);
        s_bind_0.m_ParamVec.AddToTail(13);
        s_bind_0.m_ParamVec.AddToTail(3);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_ParamVec.AddToTail(1);
        s_bind_0.m_pAdapter = (void*)&Adapter_Skydive_CalculatePitch;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_ParamVec.SetCount(5);
        s_bind_1.m_ParamVec.AddToTail(13);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_ParamVec.AddToTail(1);
        s_bind_1.m_pAdapter = (void*)&Adapter_Skydive_CalculateYaw;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_ParamVec.SetCount(5);
        s_bind_2.m_ParamVec.AddToTail(13);
        s_bind_2.m_ParamVec.AddToTail(1);
        s_bind_2.m_ParamVec.AddToTail(1);
        s_bind_2.m_ParamVec.AddToTail(1);
        s_bind_2.m_ParamVec.AddToTail(1);
        s_bind_2.m_pAdapter = (void*)&Adapter_Skydive_CalculateSpeed;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_ParamVec.SetCount(4);
        s_bind_3.m_ParamVec.AddToTail(13);
        s_bind_3.m_ParamVec.AddToTail(1);
        s_bind_3.m_ParamVec.AddToTail(1);
        s_bind_3.m_ParamVec.AddToTail(1);
        s_bind_3.m_pAdapter = (void*)&Adapter_Skydive_CalculateStrafeAngle;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(5);
        s_bind_4.m_ParamVec.AddToTail(13);
        s_bind_4.m_ParamVec.AddToTail(1);
        s_bind_4.m_ParamVec.AddToTail(1);
        s_bind_4.m_ParamVec.AddToTail(1);
        s_bind_4.m_ParamVec.AddToTail(1);
        s_bind_4.m_pAdapter = (void*)&Adapter_Skydive_UpdatePoseParameterTargets;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_5.m_ParamVec.SetCount(2);
        s_bind_5.m_ParamVec.AddToTail(13);
        s_bind_5.m_ParamVec.AddToTail(1);
        s_bind_5.m_pAdapter = (void*)&Adapter_Skydive_UpdatePoseParameters;
        Script_RegisterFunc(vm, &s_bind_5, 0, false, false);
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
        s_bind_6.m_ParamVec.SetCount(9);
        s_bind_6.m_ParamVec.AddToTail(13);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_ParamVec.AddToTail(1);
        s_bind_6.m_pAdapter = (void*)&Adapter_Skydive_CalculateVelocity;
        Script_RegisterFunc(vm, &s_bind_6, 0, false, false);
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
        s_bind_0.m_pAdapter = (void*)&Adapter_GetLobbyType;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_pAdapter = (void*)&Adapter_AmIPartyLeader;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(13);
        s_bind_2.m_pAdapter = (void*)&Adapter_IsPartyMember;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_ParamVec.SetCount(1);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&Adapter_GetTeamPendingPlayersReserved;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(1);
        s_bind_4.m_ParamVec.AddToTail(5);
        s_bind_4.m_pAdapter = (void*)&Adapter_GetTeamPendingPlayersConnecting;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_5.m_ParamVec.SetCount(1);
        s_bind_5.m_ParamVec.AddToTail(5);
        s_bind_5.m_pAdapter = (void*)&Adapter_GetTeamPendingPlayersLoading;
        Script_RegisterFunc(vm, &s_bind_5, 0, false, false);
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
        s_bind_6.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersReserved;
        Script_RegisterFunc(vm, &s_bind_6, 0, false, false);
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
        s_bind_7.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersConnecting;
        Script_RegisterFunc(vm, &s_bind_7, 0, false, false);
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
        s_bind_8.m_pAdapter = (void*)&Adapter_GetTotalPendingPlayersLoading;
        Script_RegisterFunc(vm, &s_bind_8, 0, false, false);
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
        s_bind_9.m_ParamVec.SetCount(1);
        s_bind_9.m_ParamVec.AddToTail(35);
        s_bind_9.m_pAdapter = (void*)&Adapter_DoInviteToParty;
        Script_RegisterFunc(vm, &s_bind_9, 0, false, false);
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
        s_bind_10.m_ParamVec.SetCount(1);
        s_bind_10.m_ParamVec.AddToTail(34);
        s_bind_10.m_pAdapter = (void*)&Adapter_DoInviteToBeFriend;
        Script_RegisterFunc(vm, &s_bind_10, 0, false, false);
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
        s_bind_0.m_pAdapter = (void*)&Adapter_DamageDef_GetCount;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_ParamVec.SetCount(1);
        s_bind_1.m_ParamVec.AddToTail(5);
        s_bind_1.m_pAdapter = (void*)&Adapter_DamageDef_GetName;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(5);
        s_bind_2.m_pAdapter = (void*)&Adapter_DamageDef_GetObituary;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_ParamVec.SetCount(1);
        s_bind_3.m_ParamVec.AddToTail(5);
        s_bind_3.m_pAdapter = (void*)&Adapter_DamageDef_GetDeathProtection;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(2);
        s_bind_4.m_ParamVec.AddToTail(5);
        s_bind_4.m_ParamVec.AddToTail(34);
        s_bind_4.m_pAdapter = (void*)&Adapter_Dev_DamageDef_GetSettingByKeyField;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_0.m_pAdapter = (void*)&Adapter_Origin_IsEnabled;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_pAdapter = (void*)&Adapter_Origin_IsUpToDate;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_pAdapter = (void*)&Adapter_Origin_IsOnline;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_pAdapter = (void*)&Adapter_Origin_IsReady;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_pAdapter = (void*)&Adapter_Origin_IsJoinable;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_5.m_pAdapter = (void*)&Adapter_Origin_IsOverlayAvailable;
        Script_RegisterFunc(vm, &s_bind_5, 0, false, false);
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
        s_bind_6.m_pAdapter = (void*)&Adapter_Origin_ShowInviteFriendsDialog;
        Script_RegisterFunc(vm, &s_bind_6, 0, false, false);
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
        s_bind_0.m_ParamVec.SetCount(1);
        s_bind_0.m_ParamVec.AddToTail(34);
        s_bind_0.m_pAdapter = (void*)&Adapter_ClientPreCacheLevel;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_ParamVec.SetCount(1);
        s_bind_1.m_ParamVec.AddToTail(34);
        s_bind_1.m_pAdapter = (void*)&Adapter_PreCacheLevelDuringVideo;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_ParamVec.SetCount(1);
        s_bind_2.m_ParamVec.AddToTail(34);
        s_bind_2.m_pAdapter = (void*)&Adapter_SetLevelNameForLoading;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_pAdapter = (void*)&Adapter_ClientIsPreCaching;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(1);
        s_bind_4.m_ParamVec.AddToTail(34);
        s_bind_4.m_pAdapter = (void*)&Adapter_VPKNotifyFile;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_0.m_ParamVec.SetCount(1);
        s_bind_0.m_ParamVec.AddToTail(34);
        s_bind_0.m_pAdapter = (void*)&Adapter_StartMatchmaking;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_pAdapter = (void*)&Adapter_StopMatchmaking;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_pAdapter = (void*)&Adapter_CancelMatchmaking;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_pAdapter = (void*)&Adapter_AreWeMatchmaking;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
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
        s_bind_4.m_ParamVec.SetCount(1);
        s_bind_4.m_ParamVec.AddToTail(34);
        s_bind_4.m_pAdapter = (void*)&Adapter_SetMatchmakingPlaylist;
        Script_RegisterFunc(vm, &s_bind_4, 0, false, false);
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
        s_bind_0.m_pAdapter = (void*)&Adapter_IsGameFullyInstalled;
        Script_RegisterFunc(vm, &s_bind_0, 0, false, false);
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
        s_bind_1.m_pAdapter = (void*)&Adapter_IsGamePartiallyInstalled;
        Script_RegisterFunc(vm, &s_bind_1, 0, false, false);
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
        s_bind_2.m_pAdapter = (void*)&Adapter_GetGameFullyInstalledProgress;
        Script_RegisterFunc(vm, &s_bind_2, 0, false, false);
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
        s_bind_3.m_pAdapter = (void*)&Adapter_HasNonFullyInstalledAssetsLoaded;
        Script_RegisterFunc(vm, &s_bind_3, 0, false, false);
    }
}
