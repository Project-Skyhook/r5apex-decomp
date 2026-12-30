// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine: Registers client grapple auto-aim functions with the script VM.
#include "tier0/platform.h"
#include "vscript/script_registration.h"

namespace CombatScript
{
extern "C" void Callback_140A1D5A0();
extern "C" void Callback_140A1D500();
}

// @decomp va=0x1409d8da0 symbol=GrappleAutoAim_RegisterScriptFunctions_1409D8DA0 status=cleaned name=Client_GrappleAutoAim_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrappleAutoAim_RegisterScriptFunctions_1409D8DA0(void* vm)
{
    using namespace CombatScript;
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns true if the given entity is marked as a grapple auto-aim target.";
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity target";
        entry.m_pszScriptName = "GrappleAutoAim_IsTarget";
        entry.m_pszFunction = "Client_GrappleAutoAim_IsTarget";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140A1D5A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Searches for the closest, grapple auto-aim target. Returns null if not found.";
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "entity player";
        entry.m_pszScriptName = "GrappleAutoAim_FindTarget";
        entry.m_pszFunction = "Client_GrappleAutoAim_FindTargetScript";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 13;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140A1D500;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
