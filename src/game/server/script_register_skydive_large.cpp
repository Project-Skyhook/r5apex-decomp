// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server skydive script functions.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace SkydiveScript
{
extern "C" void Callback_140C8C830();
extern "C" void Callback_140C8CA30();
extern "C" void Callback_140C8CAB0();
extern "C" void Callback_140C8CB80();
extern "C" void Callback_140C8CC80();
extern "C" void Callback_140C8CDA0();
extern "C" void Callback_140C8CEC0();
}

// @decomp va=0x140c01ee0 symbol=Script_RegisterSkydiveFunctions status=cleaned name=Script_RegisterSkydiveFunctions subsys=server_and_world
extern "C" void Script_RegisterSkydiveFunctions(void* vm)
{
    using namespace SkydiveScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 1;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_CalculatePitch";
        entry.m_pszFunction = "Skydive_CalculatePitch_Script";
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CEC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_CalculateYaw";
        entry.m_pszFunction = "Skydive_CalculateYaw_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CDA0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_CalculateSpeed";
        entry.m_pszFunction = "Skydive_CalculateSpeed_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CC80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_CalculateStrafeAngle";
        entry.m_pszFunction = "Skydive_CalculateStrafeAngle_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CB80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_UpdatePoseParameterTargets";
        entry.m_pszFunction = "Skydive_UpdatePoseParameterTargets_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CAB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_UpdatePoseParameters";
        entry.m_pszFunction = "Skydive_UpdatePoseParameters_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8CA30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Skydive_CalculateVelocity";
        entry.m_pszFunction = "Skydive_CalculateVelocity_Script";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.ReserveParameters(9);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C8C830;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
