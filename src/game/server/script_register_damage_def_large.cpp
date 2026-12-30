// @decomp-remove-flags /GT
// @decomp-flags /GA
// Registers server script functions for damage definition queries.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include <intrin.h>

namespace DamageDefScript
{
struct RuntimeEntry : ScriptRegistration::DefaultBinding
{
    RuntimeEntry()
    {
        _ReadWriteBarrier();
        m_ParamVec.m_Memory.m_pMemory = nullptr;
        m_ParamVec.m_Memory.m_nAllocationCount = 0;
        m_ParamVec.m_Memory.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

extern "C" void* g_Script_14D4EA680;
extern "C" void Callback_140C86810();
extern "C" void Callback_140C869B0();
extern "C" void Callback_140C86A50();
extern "C" void Callback_140C86AF0();
extern "C" void Callback_140C86B80();
}

// @decomp va=0x140c38d80 symbol=Script_RegisterDamageDefFunctions status=cleaned name=Script_RegisterDamageDefFunctions subsys=server_and_world
extern "C" void Script_RegisterDamageDefFunctions()
{
    using namespace DamageDefScript;
    void* vm = g_Script_14D4EA680;
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get number of damage defs defined";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DamageDef_GetCount";
        entry.m_pszFunction = "DamageDef_GetCount";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = (void*)&Callback_140C86B80;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get damage def name";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DamageDef_GetName";
        entry.m_pszFunction = "DamageDef_GetName";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C86AF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DamageDef_GetObituary";
        entry.m_pszFunction = "DamageDef_GetObituary";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C86A50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DamageDef_GetDeathProtection";
        entry.m_pszFunction = "DamageDef_GetDeathProtection";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C869B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Dev_DamageDef_GetSettingByKeyField";
        entry.m_pszFunction = "Script_DamageDef_GetSettingByKeyField";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 36;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_140C86810;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
