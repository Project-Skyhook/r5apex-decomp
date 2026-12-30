// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine audio/script layer: registers SmartAmmo custom fraction source script bindings.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace AudioScript
{
extern "C" void* g_Script_14D4EA680;
extern "C" void Callback_1410473F0();
extern "C" void Callback_141047320();
extern "C" void Callback_141047240();
}

// @decomp va=0x1410464a0 symbol=Miles_RegisterSmartAmmo_1410464A0 status=cleaned name=Miles_RegisterSmartAmmo subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RegisterSmartAmmo_1410464A0()
{
    using namespace AudioScript;
    void* vm = g_Script_14D4EA680;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Set a source for a lock-on warning";
        entry.m_pszScriptName = "SmartAmmo_SetCustomFractionSource";
        entry.m_pszFunction = "Script_SmartAmmo_Server_SetCustomFractionSource";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1410473F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Clear a source for a lock-on warning. Pass in null for target player to clear all lock-on warnings for the given source.";
        entry.m_pszScriptName = "SmartAmmo_ClearCustomFractionSource";
        entry.m_pszFunction = "Script_SmartAmmo_Server_ClearCustomFractionSource";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_141047320;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get the current fraction value for the given source and target";
        entry.m_pszScriptName = "SmartAmmo_GetCustomFractionSource";
        entry.m_pszFunction = "Script_SmartAmmo_Server_GetCustomFractionSource";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_141047240;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
