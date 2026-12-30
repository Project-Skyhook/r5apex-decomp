// Shared weapons: registers SmartAmmo script functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include <intrin.h>

namespace ClientSmartAmmoScript
{
extern "C" void Callback_140A1C7D0();
extern "C" void Callback_140A1C6F0();
extern "C" void Callback_140A1C610();
extern "C" void Callback_140A1C580();
extern "C" void Callback_140A1C4F0();

static FORCEINLINE void Append(ScriptRegistration::ParamVec& args, int value)
{
    int index = args.m_Size;
    s64 extra = s64(index + 1) - args.m_Memory.m_nAllocationCount;
    if (extra > 0)
        UtlMem4_Grow(&args, extra);
    args.m_Size++;
    args.m_Memory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))] = value;
}
}

// @decomp va=0x1409f6a30 symbol=RegisterSmartAmmoFunctions_1409F6A30 status=cleaned name=RegisterSmartAmmoFunctions subsys=weapons_and_combat
extern "C" void RegisterSmartAmmoFunctions_1409F6A30(void* vm)
{
    using namespace ClientSmartAmmoScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns maximum bursts to fire on a single target";
        entry.m_pszScriptName = "SmartAmmo_GetMaxTargetedBurst";
        entry.m_pszFunction = "SmartAmmo_GetMaxTargetedBurst_Script";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140A1C7D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns time it will take to lock onto given target";
        entry.m_pszScriptName = "SmartAmmo_GetTargetingTime";
        entry.m_pszFunction = "SmartAmmo_GetTargetingTime_Script";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140A1C6F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns maximum value the lock \"fraction\" can have";
        entry.m_pszScriptName = "SmartAmmo_GetTargetMaxLocks";
        entry.m_pszFunction = "SmartAmmo_GetTargetMaxLocks_Script";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140A1C610;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns whether the given weapon is tracking the given entity";
        entry.m_pszScriptName = "SmartAmmo_IsTrackingEntity";
        entry.m_pszFunction = "SmartAmmo_IsTrackingEntity_Script";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140A1C580;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns true if this is a valid smart ammo target";
        entry.m_pszScriptName = "SmartAmmo_IsValidTarget";
        entry.m_pszFunction = "SmartAmmo_IsValidTarget_Script";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140A1C4F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
