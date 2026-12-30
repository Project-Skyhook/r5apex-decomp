// Server script registration for script mover functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace ScriptMoverScript
{
extern "C" void Callback_1407AD660();
}

// @decomp va=0x140c29420 symbol=Script_RegisterScriptMoverFunctions status=cleaned name=Script_RegisterScriptMoverFunctions subsys=server_and_world
extern "C" void Script_RegisterScriptMoverFunctions(void* vm)
{
    using namespace ScriptMoverScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "";
        entry.m_pszScriptName = "ScriptMover_UseNewTrain";
        entry.m_pszFunction = "ScriptMover_UseNewTrain";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1407AD660;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
