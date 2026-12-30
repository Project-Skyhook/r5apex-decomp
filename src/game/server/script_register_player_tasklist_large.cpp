// Server script registration for player tasklist functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace PlayerTasklistScript
{
extern "C" void* g_Script_14D4EA680;
extern "C" void Callback_140C8B8B0();
}

// @decomp va=0x140c06b20 symbol=Script_RegisterPlayerTasklistFunctions status=cleaned name=Script_RegisterPlayerTasklistFunctions subsys=server_and_world
extern "C" void Script_RegisterPlayerTasklistFunctions()
{
    using namespace PlayerTasklistScript;
    void* vm = g_Script_14D4EA680;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 13;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "CreatePlayerTasklist";
        entry.m_pszFunction = "Script_CreatePlayerTasklist";
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C8B8B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
