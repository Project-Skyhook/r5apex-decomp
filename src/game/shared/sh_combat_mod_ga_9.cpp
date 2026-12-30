// Turret: registers script callback bindings for turret creation.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace TurretCreationScript
{
extern "C" void Callback_140FE1BE0();
extern "C" void Callback_140FE1B60();
}

extern "C" void* g_VM_14D4EA680;

// @decomp va=0x140fbd4f0 symbol=RegisterTurretCreationFunctions status=cleaned name=RegisterTurretCreationFunctions subsys=weapons_and_combat
extern "C" void RegisterTurretCreationFunctions()
{
    using namespace TurretCreationScript;
    void* vm = g_VM_14D4EA680;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "";
        entry.m_pszArgTypes = "vector origin, vector angles, entity ownerEnt, asset turretModel, string turretSettingsName";
        entry.m_pszScriptName = "CreateTurretEnt";
        entry.m_pszFunction = "Script_CreateTurretEnt";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0xd;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_140FE1BE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszArgTypes = "vector origin, vector angles, entity ownerEnt, asset model";
        entry.m_pszScriptName = "CreateControlPanelEnt";
        entry.m_pszFunction = "Script_CreateControlPanelEnt";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0xd;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_140FE1B60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
