// @decomp-flags /GA
// Source Engine: Registers leech script functions with the script VM.
#include "tier0/platform.h"
#include "vscript/script_registration.h"

namespace CombatScript
{
extern "C" void Leech_IsLeechable_Script_140A1D460();
}

// @decomp va=0x1409d9910 symbol=Leech_RegisterScriptFunctions_1409D9910 status=cleaned name=Leech_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Leech_RegisterScriptFunctions_1409D9910(void* vm)
{
    using namespace CombatScript;
    static ScriptRegistration::StaticBinding entry;
    entry.m_nReturnType = 6;
    entry.m_ParamVec.m_Size = 0;
    entry.m_pszDescription = "Mark the entity as able to be leeched";
    entry.m_pszScriptName = "Leech_IsLeechable";
    entry.m_pszFunction = "Leech_IsLeechable_Script";
    entry.m_pParamTypes = nullptr;
    entry.m_nParamCount = 0;
    entry.m_bIsStatic = 0;
    entry.m_pszReturnType = nullptr;
    entry.m_pszArgTypes = nullptr;
    entry.m_nFlags = 0;
    entry.m_ParamVec.ReserveParameters(1);
    entry.m_ParamVec.AddParameter(13);
    entry.m_pAdapter = (void*)&Leech_IsLeechable_Script_140A1D460;
    Register_141058EA0(vm, &entry, nullptr, false, false);
}
