// @decomp-flags /GA /fp:precise
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace
{
extern "C" void*** g_PlatformService_14D415040;
extern "C" void DevWarning_8ddb70(const char*, ...);

template<int Offset>
static FORCEINLINE void SetProgress(float progress)
{
    if (progress < 0.0f || progress > 1.0f)
        DevWarning_8ddb70("Progress must be in interval [0, 1] (%f)", progress);
    else
    {
        using Setter = void (*)(void*, float);
        reinterpret_cast<Setter>((*g_PlatformService_14D415040)[Offset / sizeof(void*)])(g_PlatformService_14D415040, progress);
    }
}
}

// @decomp va=0x14082d7f0 symbol=Script_Durango_SetGameProgress status=cleaned name=Script_Durango_SetGameProgress subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Durango_SetGameProgress(float progress)
{
    SetProgress<0x4b8>(progress);
}

// @decomp va=0x14082d830 symbol=Script_Durango_SetSpProgress status=cleaned name=Script_Durango_SetSpProgress subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Durango_SetSpProgress(float progress)
{
    SetProgress<0x4c0>(progress);
}

// @decomp va=0x14082d870 symbol=Script_Durango_SetCollectiblesFound status=cleaned name=Script_Durango_SetCollectiblesFound subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_Durango_SetCollectiblesFound(int count)
{
    if (count < 0)
        DevWarning_8ddb70("Count must be >= 0 (%d)", count);
    else
    {
        using Setter = void (*)(void*, int);
        reinterpret_cast<Setter>((*g_PlatformService_14D415040)[0x4c8 / sizeof(void*)])(g_PlatformService_14D415040, count);
    }
}

namespace PlatformScriptRegistration
{
struct ParamVec
{
    u8 data[0x10];
    s32 m_nAlloc;
    s32 pad14;
    s32 m_nSize;
    s32 pad1c;
    void Clear();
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
    u8          m_pad68[0x08];     // +0x68
    ScriptFuncBinding();
    ~ScriptFuncBinding();
};
} // namespace PlatformScriptRegistration

using namespace PlatformScriptRegistration;

extern "C"
{
    void ScriptFuncBinding_Ctor(ScriptFuncBinding* b);
    void ScriptFuncBinding_Dtor(void* p);
    void ScriptParamVec_Clear(void* v);
    void ScriptVM_RegisterFunction(void* vm, ScriptFuncBinding* b, bool bFlag);
    void ScriptVM_RegisterFunctionEx(void* vm, ScriptFuncBinding* b, bool bFlag, s32 nFlag, bool bStack);
    void ScriptVM_RegisterConstant(void* vm, const char* name, int val);
    void PlatformScript_tail_140830D20(void* vm);
    void PlatformScript_bind_140698290(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_140698F10(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_1406993D0(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_1408432C0(ScriptFuncBinding* b, void* fn);
    void PlatformScript_fn_14082D590();
    void PlatformScript_fn_14082D790();
    void PlatformScript_fn_14082D7B0();
    void ScriptAdapter_0();
    void ScriptAdapter_1();
    void ScriptAdapter_2();
    void ScriptAdapter_3();
    void ScriptAdapter_4();
    void ScriptAdapter_5();
    void ScriptAdapter_6();
    void ScriptAdapter_7();
    void ScriptAdapter_8();
    void ScriptAdapter_9();
    void ScriptAdapter_10();
    void ScriptAdapter_11();
    void ScriptAdapter_12();
    void ScriptAdapter_13();
    void ScriptAdapter_14();
    void ScriptAdapter_15();
    void ScriptAdapter_16();
    void ScriptAdapter_17();
    void ScriptAdapter_18();
    void ScriptAdapter_19();
    void ScriptAdapter_20();
    void ScriptAdapter_21();
    void ScriptAdapter_22();
    void ScriptAdapter_23();
    void ScriptAdapter_29();
    void ScriptAdapter_30();
    void ScriptAdapter_31();
    void ScriptAdapter_32();
    void ScriptAdapter_33();
    void ScriptAdapter_34();
    void ScriptAdapter_35();
    void ScriptAdapter_36();
    void ScriptAdapter_37();
    void ScriptAdapter_38();
    void ScriptAdapter_39();
    void ScriptAdapter_40();
    void ScriptAdapter_41();
    void ScriptAdapter_42();
    void ScriptAdapter_43();
    void ScriptAdapter_44();
    void ScriptAdapter_45();
    void ScriptAdapter_46();
    void ScriptAdapter_47();
    void ScriptAdapter_48();
    void ScriptAdapter_49();
    void ScriptAdapter_50();
    void ScriptAdapter_51();
    void ScriptAdapter_52();
    void ScriptAdapter_53();
    void ScriptAdapter_54();
    void ScriptAdapter_55();
    void ScriptAdapter_56();
    void ScriptAdapter_57();
    void ScriptAdapter_58();
}

ScriptFuncBinding::ScriptFuncBinding() { ScriptFuncBinding_Ctor(this); }
ScriptFuncBinding::~ScriptFuncBinding() { ScriptFuncBinding_Dtor(this); }
void ParamVec::Clear() { ScriptParamVec_Clear(this); }

// @decomp va=0x1408310c0 symbol=RegisterPlatformScriptFuncs_1408310C0 status=cleaned name=Client_RegisterPlatformScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterPlatformScriptFuncs_1408310C0(void* vm)
{
    {
        static ScriptFuncBinding b;
        b.m_nReturnType = 6;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are running on a PS4.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_IsPs4";
        b.m_pszFunction = "Ps4_IsPs4";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Starts a validation of PS plus membership.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Schedule";
        b.m_pszFunction = "Ps4_CheckPlus_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_1;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Checks the status of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Running";
        b.m_pszFunction = "Ps4_CheckPlus_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_2;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Checks the outcome of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Allowed";
        b.m_pszFunction = "Ps4_CheckPlus_Allowed";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_3;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Checks the results of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_GetLastRequestResults";
        b.m_pszFunction = "Ps4_CheckPlus_GetLastRequestResults";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_4;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "if the user has a chat restriction and the platform requires us to tell them, do it";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_ShowChatRestrictionNotice";
        b.m_pszFunction = "Plat_ShowChatRestrictionNotice";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_5;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "if the user has a ugc restriction and the platform requires us to tell them, do it";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_ShowUGCRestrictionNotice";
        b.m_pszFunction = "Plat_ShowUGCRestrictionNotice";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_6;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if the common system dialog is currently being drawn";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_IsSystemMessageDialogOpen";
        b.m_pszFunction = "Plat_IsSystemMessageDialogOpen";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_7;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Unlocks an achievement by ID on the respective platform";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_UnlockAchievementByID";
        b.m_pszFunction = "Plat_UnlockAchievementByID";
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_140698290(&b, (void*)&PlatformScript_fn_14082D590);
        b.m_pAdapter = (void*)&ScriptAdapter_8;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Starts a join dialog of PS plus membership.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Schedule";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_9;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Checks the status of the last Ps4_ScreenPlusDialog_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Running";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_10;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Checks the outcome of the last Ps4_ScreenPlusDialog_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Allowed";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Allowed";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_11;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Schedule the running of the PSN login dialog.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_LoginDialog_Schedule";
        b.m_pszFunction = "Ps4_LoginDialog_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_12;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Is the PSN login dialog still running.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_LoginDialog_Running";
        b.m_pszFunction = "Ps4_LoginDialog_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_13;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Are we logged into the PS Network.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_PSN_Is_Loggedin";
        b.m_pszFunction = "Ps4_PSN_Is_Loggedin";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_14;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Asks if the PS4 networking has been resolved.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isUserNetworkingResolved";
        b.m_pszFunction = "PS4_isUserNetworkingResolved";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_15;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Asks if the PS4 networking is enabled.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isUserNetworkingEnabled";
        b.m_pszFunction = "PS4_isUserNetworkingEnabled";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_16;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Ask what the last resolution state was!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_getUserNetworkingResolution";
        b.m_pszFunction = "PS4_getUserNetworkingResolution";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_17;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Removed the delay on any retest of UserNetworkingEnabled!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_ScheduleUserNetworkingEnabledTest";
        b.m_pszFunction = "PS4_ScheduleUserNetworkingEnabledTest";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_18;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Get the Return code from last run!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_getUserNetworkingErrorStatus";
        b.m_pszFunction = "PS4_getUserNetworkingErrorStatus";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_19;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Get state of network for device.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isNetworkingDown";
        b.m_pszFunction = "PS4_isNetworkingDown";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_20;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszScriptName = "PS4_canInviteFriends";
        b.m_pszFunction = "PS4_canInviteFriends";
        b.m_pszDescription = "Returns true if you are in a state where you can invite friends.";
        b.m_pAdapter = (void*)&ScriptAdapter_21;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if the currently signed in user has age restriction to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_is_NetworkStatusAgeRestriction";
        b.m_pszFunction = "PS4_is_NetworkStatusAgeRestriction";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_22;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if a different signed in user has age restriction to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_is_NetworkStatusAgeRestrictionOther";
        b.m_pszFunction = "PS4_is_NetworkStatusAgeRestrictionOther";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_23;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    ScriptVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_UNKNOWN", 0);
    ScriptVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_OK", 1);
    ScriptVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_NOT_LOGGED_IN", 2);
    ScriptVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_IN_ERROR", 3);
    ScriptVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_AGE_RESTRICTION", 4);
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are running on a Durango.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsDurango";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsDurango";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_29;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are in the error screen. eg. \"User signed out!\"";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InErrorScreen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InErrorScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_30;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "The error string that should be displayed while in the error screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetErrorString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetErrorString";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_31;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Show the account picker UI. This should only be called when Durango_IsSignedIn is true.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_ShowAccountPicker";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_ShowAccountPicker";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_32;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Discard the current user/controller pair and go to the splash screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GoToSplashScreen";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_GoToSplashScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_33;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are in the splash screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InSplashScreen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InSplashScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_34;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are in the middle of async signing in (eg. loading profile, checking if we have permission to play multiplayer).";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsSigningIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsSigningIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_35;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we have a signed-in user on Durango.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_IsSignedIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_IsSignedIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_36;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns the current game display name as a string. Valid only if Console_IsSignedIn is true.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetGameDisplayName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetGameDisplayName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_37;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if the user has skipped sign in. Always false in retail build.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_SkippedSignIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_SkippedSignIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_38;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Gets the number of members in the X1 party. This may be different to the number of party members in your game with you.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetNumPartyMembers";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetNumPartyMembers";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_39;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Creates a party of one if required. Call this when you press 'PLAY' in the main menu.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_CreatePartyOfOneIfRequired";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_CreatePartyOfOneIfRequired";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if you are in a state where you can invite friends.";
        b.m_pszScriptName = "Durango_CanInviteFriends";
        b.m_ParamVec.m_nSize = 0;
        b.m_pszFunction = "Script_Durango_CanInviteFriends";
        b.m_pParamTypes = nullptr;
        b.m_pAdapter = (void*)&ScriptAdapter_41;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Invite your friends to join your party.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InviteFriends";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InviteFriends";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_42;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Leave the X1 party.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_LeaveParty";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_LeaveParty";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_43;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if controller is disconnected post-main menu.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsControllerDisconnected";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsControllerDisconnected";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_44;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are currently in a suspended state";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsSuspended";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsSuspended";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_45;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if we are currently online. eg: connected to the internet";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_IsOnline";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_IsOnline";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_46;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Triggers an async check for user permissions. If user does not have permission they are sent back to splash with error. Call when user presses 'PLAY'.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_VerifyMultiplayerPermissions";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_VerifyMultiplayerPermissions";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_47;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns true if the currently signed in user has permission to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_HasPermissionToPlayMultiplayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_HasPermissionToPlayMultiplayer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_48;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Returns whether the signed in Durango player is a guest";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsGuest";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsGuest";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_49;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Call when entering the lobby ( int gamemodeId, int difficultyLevelId )";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_OnLobbySessionStart";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_OnLobbySessionStart";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_140698F10(&b, (void*)&PlatformScript_fn_14082D790);
        b.m_pAdapter = (void*)&ScriptAdapter_50;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Call when starting a multiplayer round ( int gamemodeId, int mapId, int difficultyLevelId, int roundId, int matchTypeId )";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_OnMultiplayerRoundStart";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_OnMultiplayerRoundStart";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_1408432C0(&b, (void*)&PlatformScript_fn_14082D7B0);
        b.m_pAdapter = (void*)&ScriptAdapter_51;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Update the currently signed in Durango player's game progress [0, 1]";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_SetGameProgress";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_SetGameProgress";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_1406993D0(&b, (void*)&Script_Durango_SetGameProgress);
        b.m_pAdapter = (void*)&ScriptAdapter_52;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Update the currently signed in Durango player's SP progress [0, 1]";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_SetSpProgress";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_SetSpProgress";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_1406993D0(&b, (void*)&Script_Durango_SetSpProgress);
        b.m_pAdapter = (void*)&ScriptAdapter_53;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Update the currently signed in Durango player's number of collectibles found";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_SetCollectiblesFound";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_SetCollectiblesFound";
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        PlatformScript_bind_140698290(&b, (void*)&Script_Durango_SetCollectiblesFound);
        b.m_pAdapter = (void*)&ScriptAdapter_54;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Gets the current player's XUID";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetXUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetXUID";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_55;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_nSize = 0;
        b.m_pszDescription = "Show the Durango help window (probably snapped) that has a game manual. Returns true if the window will be shown";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_ShowHelpWindow";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_ShowHelpWindow";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_56;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunctionEx(vm, &b, false, 0x0, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsJoinable";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsJoinable";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_57;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "";
        b.m_ParamVec.Clear();
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_OpenPartyApp";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_OpenPartyApp";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_58;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &b, false);
    }
    PlatformScript_tail_140830D20(vm);
}
