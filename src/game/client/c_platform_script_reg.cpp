// @decomp-flags /GA /fp:precise
// @decomp-remove-flag /GT
#include "vscript/script_registration.h"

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
using ScriptRegistration::ParamVec;
using ScriptRegistration::ScriptFuncBinding;
} // namespace PlatformScriptRegistration

using namespace PlatformScriptRegistration;

extern "C"
{
    void PlatformScript_tail_140830D20(void* vm);
    void PlatformScript_bind_140698290(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_140698F10(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_1406993D0(ScriptFuncBinding* b, void* fn);
    void PlatformScript_bind_1408432C0(ScriptFuncBinding* b, void* fn);
    void PlatformScript_fn_14082D590();
    void PlatformScript_fn_14082D790();
    void PlatformScript_fn_14082D7B0();
    void ScriptAdapter_0_1407AD660();
    void SQ_Client_if_bool0_8476f0();
    void SQ_Client_if_bool0_847690();
    void SQ_Client_if_bool0_847630();
    void SQ_ReadGlobal_140847590();
    void SQ_Client_if_void0_847540();
    void SQ_Client_if_void0_8474f0();
    void SQ_Client_if_bool0_847490();
    void SqHudSysCall528();
    void SQ_Client_if_bool0_8473b0();
    void SQ_Client_if_bool0_847350();
    void SQ_Client_if_bool0_8472f0();
    void SQ_Client_if_bool0_847290();
    void SQ_Client_if_bool0_847230();
    void SQ_Client_if_bool0_8471d0();
    void SQ_Client_if_bool0_847170();
    void SQ_Client_if_bool0_847110();
    void SQ_ReadGlobal_140847070();
    void SQ_Client_if_void0_847020();
    void SQ_ReadGlobal_140846F80();
    void SQ_Client_if_bool0_846f20();
    void SQ_Client_if_bool0_846ec0();
    void SQ_Client_if_bool0_846e60();
    void SQ_Client_if_bool0_846e00();
    void ScriptAdapter_29_1407AD660();
    void SQ_Client_if_bool0_846da0();
    void SQ_Client_if_str0_846d40();
    void SQ_Client_if_void0_846cf0();
    void SQ_Client_if_void0_846ca0();
    void SQ_Client_if_bool0_846c40();
    void SQ_Client_if_bool0_846be0();
    void SQ_Client_if_bool0_846b80();
    void SQ_Client_if_str0_846b20();
    void SQ_Client_if_bool0_846ac0();
    void SQ_ReadGlobal_140846A20();
    void SQ_Client_if_void0_8469d0();
    void SQ_Client_if_bool0_846970();
    void SQ_CheckEngineReadyPair();
    void SQ_Client_if_void0_8468b0();
    void SQ_Client_if_bool0_846850();
    void SQ_Client_if_bool0_8467f0();
    void SQ_Client_if_bool0_846790();
    void SQ_Client_if_void0_846740();
    void SQ_Client_if_bool0_8466e0();
    void SQ_Client_if_bool0_846680();
    void SQ_Client4_gen_vcall_846600();
    void SQ_Client4_gen_vcall_846540();
    void GF_8464B0();
    void GF_846420();
    void SqHudSysCall4C8();
    void SqHudSysGetFormattedStr();
    void SQ_Client_if_bool0_8462a0();
    void SQ_Client_if_bool0_846240();
    void SQ_Client_if_void0_8461f0();
}

// @decomp va=0x1408310c0 symbol=RegisterPlatformScriptFuncs_1408310C0 status=cleaned name=Client_RegisterPlatformScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterPlatformScriptFuncs_1408310C0(void* vm)
{
    {
        static ScriptFuncBinding b;
        b.m_nReturnType = 6;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are running on a PS4.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_IsPs4";
        b.m_pszFunction = "Ps4_IsPs4";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_0_1407AD660;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Starts a validation of PS plus membership.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Schedule";
        b.m_pszFunction = "Ps4_CheckPlus_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8476f0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Checks the status of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Running";
        b.m_pszFunction = "Ps4_CheckPlus_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847690;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Checks the outcome of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_Allowed";
        b.m_pszFunction = "Ps4_CheckPlus_Allowed";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847630;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Checks the results of the last Ps4_CheckPlus_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_CheckPlus_GetLastRequestResults";
        b.m_pszFunction = "Ps4_CheckPlus_GetLastRequestResults";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_ReadGlobal_140847590;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "if the user has a chat restriction and the platform requires us to tell them, do it";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_ShowChatRestrictionNotice";
        b.m_pszFunction = "Plat_ShowChatRestrictionNotice";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_847540;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "if the user has a ugc restriction and the platform requires us to tell them, do it";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_ShowUGCRestrictionNotice";
        b.m_pszFunction = "Plat_ShowUGCRestrictionNotice";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_8474f0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if the common system dialog is currently being drawn";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Plat_IsSystemMessageDialogOpen";
        b.m_pszFunction = "Plat_IsSystemMessageDialogOpen";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847490;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&SqHudSysCall528;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Starts a join dialog of PS plus membership.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Schedule";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8473b0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Checks the status of the last Ps4_ScreenPlusDialog_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Running";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847350;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Checks the outcome of the last Ps4_ScreenPlusDialog_Schedule.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_ScreenPlusDialog_Allowed";
        b.m_pszFunction = "Ps4_ScreenPlusDialog_Allowed";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8472f0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Schedule the running of the PSN login dialog.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_LoginDialog_Schedule";
        b.m_pszFunction = "Ps4_LoginDialog_Schedule";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847290;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Is the PSN login dialog still running.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_LoginDialog_Running";
        b.m_pszFunction = "Ps4_LoginDialog_Running";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847230;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Are we logged into the PS Network.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Ps4_PSN_Is_Loggedin";
        b.m_pszFunction = "Ps4_PSN_Is_Loggedin";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8471d0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Asks if the PS4 networking has been resolved.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isUserNetworkingResolved";
        b.m_pszFunction = "PS4_isUserNetworkingResolved";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847170;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Asks if the PS4 networking is enabled.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isUserNetworkingEnabled";
        b.m_pszFunction = "PS4_isUserNetworkingEnabled";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_847110;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Ask what the last resolution state was!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_getUserNetworkingResolution";
        b.m_pszFunction = "PS4_getUserNetworkingResolution";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_ReadGlobal_140847070;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Removed the delay on any retest of UserNetworkingEnabled!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_ScheduleUserNetworkingEnabledTest";
        b.m_pszFunction = "PS4_ScheduleUserNetworkingEnabledTest";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_847020;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Get the Return code from last run!";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_getUserNetworkingErrorStatus";
        b.m_pszFunction = "PS4_getUserNetworkingErrorStatus";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_ReadGlobal_140846F80;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Get state of network for device.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_isNetworkingDown";
        b.m_pszFunction = "PS4_isNetworkingDown";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846f20;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszScriptName = "PS4_canInviteFriends";
        b.m_pszFunction = "PS4_canInviteFriends";
        b.m_pszDescription = "Returns true if you are in a state where you can invite friends.";
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846ec0;
        b.m_pParamTypes = nullptr;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if the currently signed in user has age restriction to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_is_NetworkStatusAgeRestriction";
        b.m_pszFunction = "PS4_is_NetworkStatusAgeRestriction";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846e60;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if a different signed in user has age restriction to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "PS4_is_NetworkStatusAgeRestrictionOther";
        b.m_pszFunction = "PS4_is_NetworkStatusAgeRestrictionOther";
        b.m_nParamCount = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846e00;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    CSquirrelVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_UNKNOWN", 0);
    CSquirrelVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_OK", 1);
    CSquirrelVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_NOT_LOGGED_IN", 2);
    CSquirrelVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_IN_ERROR", 3);
    CSquirrelVM_RegisterConstant(vm, "PS4_NETWORK_STATUS_AGE_RESTRICTION", 4);
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are running on a Durango.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsDurango";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsDurango";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&ScriptAdapter_29_1407AD660;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are in the error screen. eg. \"User signed out!\"";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InErrorScreen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InErrorScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846da0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "The error string that should be displayed while in the error screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetErrorString";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetErrorString";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_str0_846d40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Show the account picker UI. This should only be called when Durango_IsSignedIn is true.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_ShowAccountPicker";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_ShowAccountPicker";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_846cf0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Discard the current user/controller pair and go to the splash screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GoToSplashScreen";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_GoToSplashScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_846ca0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are in the splash screen.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InSplashScreen";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InSplashScreen";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846c40;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are in the middle of async signing in (eg. loading profile, checking if we have permission to play multiplayer).";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsSigningIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsSigningIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846be0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we have a signed-in user on Durango.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_IsSignedIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_IsSignedIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846b80;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns the current game display name as a string. Valid only if Console_IsSignedIn is true.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetGameDisplayName";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetGameDisplayName";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_str0_846b20;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if the user has skipped sign in. Always false in retail build.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_SkippedSignIn";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_SkippedSignIn";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846ac0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Gets the number of members in the X1 party. This may be different to the number of party members in your game with you.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetNumPartyMembers";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetNumPartyMembers";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_ReadGlobal_140846A20;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 5;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Creates a party of one if required. Call this when you press 'PLAY' in the main menu.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_CreatePartyOfOneIfRequired";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_CreatePartyOfOneIfRequired";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_8469d0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_pszDescription = "Returns true if you are in a state where you can invite friends.";
        b.m_pszScriptName = "Durango_CanInviteFriends";
        b.m_ParamVec.m_Size = 0;
        b.m_pszFunction = "Script_Durango_CanInviteFriends";
        b.m_pParamTypes = nullptr;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846970;
        b.m_nParamCount = 0;
        b.m_bIsStatic = 0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Invite your friends to join your party.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_InviteFriends";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_InviteFriends";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_CheckEngineReadyPair;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Leave the X1 party.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_LeaveParty";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_LeaveParty";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_8468b0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if controller is disconnected post-main menu.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsControllerDisconnected";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsControllerDisconnected";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846850;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are currently in a suspended state";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsSuspended";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsSuspended";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8467f0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if we are currently online. eg: connected to the internet";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_IsOnline";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_IsOnline";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846790;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Triggers an async check for user permissions. If user does not have permission they are sent back to splash with error. Call when user presses 'PLAY'.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_VerifyMultiplayerPermissions";
        b.m_nParamCount = 0;
        b.m_nReturnType = 0;
        b.m_pszFunction = "Script_Durango_VerifyMultiplayerPermissions";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_void0_846740;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns true if the currently signed in user has permission to play multiplayer.";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Console_HasPermissionToPlayMultiplayer";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Console_HasPermissionToPlayMultiplayer";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8466e0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Returns whether the signed in Durango player is a guest";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_IsGuest";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_IsGuest";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846680;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&SQ_Client4_gen_vcall_846600;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&SQ_Client4_gen_vcall_846540;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&GF_8464B0;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&GF_846420;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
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
        b.m_pAdapter = (void*)&SqHudSysCall4C8;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Gets the current player's XUID";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_GetXUID";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_GetXUID";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SqHudSysGetFormattedStr;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 34;
        Register_141058EA0(vm, &b, nullptr, false, false);
    }
    {
        static ScriptFuncBinding b;
        b.m_ParamVec.m_Size = 0;
        b.m_pszDescription = "Show the Durango help window (probably snapped) that has a game manual. Returns true if the window will be shown";
        b.m_pParamTypes = nullptr;
        b.m_pszScriptName = "Durango_ShowHelpWindow";
        b.m_nParamCount = 0;
        b.m_pszFunction = "Script_Durango_ShowHelpWindow";
        b.m_bIsStatic = 0;
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_8462a0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        Register_141058EA0(vm, &b, nullptr, false, false);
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
        b.m_pAdapter = (void*)&SQ_Client_if_bool0_846240;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        b.m_nReturnType = 6;
        CSquirrelVM_RegisterFunction(vm, &b, false);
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
        b.m_pAdapter = (void*)&SQ_Client_if_void0_8461f0;
        b.m_pszReturnType = nullptr;
        b.m_pszArgTypes = nullptr;
        b.m_nFlags = 0;
        CSquirrelVM_RegisterFunction(vm, &b, false);
    }
    PlatformScript_tail_140830D20(vm);
}
