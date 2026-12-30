// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server status effect script functions.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace StatusEffectScript
{
extern "C" void Callback_140C86C10();
extern "C" void Callback_140C86CE0();
extern "C" void Callback_140C86DB0();
extern "C" void Callback_140C86FE0();
extern "C" void Callback_140C870E0();
extern "C" void Callback_140C871A0();
extern "C" void Callback_140C87240();
extern "C" void Callback_140C87310();
extern "C" void Callback_140C873E0();
extern "C" void Callback_140C874B0();
extern "C" void Callback_140C87530();
extern "C" void Callback_140C87620();
extern "C" void Callback_140C876D0();
extern "C" void Callback_140C877B0();
extern "C" void Callback_140C87880();
}

// @decomp va=0x140c35460 symbol=Script_RegisterStatusEffectFunctions status=cleaned name=Script_RegisterStatusEffectFunctions subsys=server_and_world
extern "C" void Script_RegisterStatusEffectFunctions(void* vm)
{
    using namespace StatusEffectScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 5;
        entry.m_pszDescription = "Adds a status effect that will stop automatically after a given time. Applies the effect immediately and returns a handle to it (or SE_INVALID_HANDLE if code could not allocate a new status effect). This can cause mispredictions on players if the effect is only applied on the server, but is safe to use if the status doesn't affect player movement or weapon usage, or if it's called in predicted client script too (like a weapon attack callback).";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect, float severity01, float duration, float easeOut";
        entry.m_pszScriptName = "StatusEffect_AddTimed";
        entry.m_pszFunction = "Script_StatusEffect_AddTimed";
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C87880;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Adds a status effect that will stop automatically after a given time. The effect is briefly delayed so that the client can predict it properly, so a handle is not returned.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect, float severity01, float duration, float easeOut";
        entry.m_pszScriptName = "StatusEffect_AddTimed_PredictionFriendly";
        entry.m_pszFunction = "Script_StatusEffect_AddTimed_PredictionFriendly";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C877B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Adds a status effect. Returns SE_INVALID_HANDLE if code could not allocate a new status effect.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect, float severity01";
        entry.m_pszScriptName = "StatusEffect_AddEndless";
        entry.m_pszFunction = "Script_StatusEffect_AddEndless";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C876D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Stops a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity ent, int effectHandle";
        entry.m_pszScriptName = "StatusEffect_Stop";
        entry.m_pszFunction = "Script_StatusEffect_Stop";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C87620;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Stops all status effects of a given type. Returns the number that were stopped.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect";
        entry.m_pszScriptName = "StatusEffect_StopAllOfType";
        entry.m_pszFunction = "Script_StatusEffect_StopAllOfType";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C87530;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Stops all status effects regardless of type";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity ent";
        entry.m_pszScriptName = "StatusEffect_StopAll";
        entry.m_pszFunction = "Script_StatusEffect_StopAll";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140C874B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets the max severity of a given status effect type";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect";
        entry.m_pszScriptName = "StatusEffect_GetSeverity";
        entry.m_pszFunction = "Script_StatusEffect_GetSeverity";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C873E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets the longest time remaining of a given status effect type";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect";
        entry.m_pszScriptName = "StatusEffect_GetTimeRemaining";
        entry.m_pszFunction = "Script_StatusEffect_GetTimeRemaining";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C87310;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "array< float >";
        entry.m_pszArgTypes = "entity ent";
        entry.m_pszScriptName = "StatusEffect_GetAllSeverity";
        entry.m_pszFunction = "Script_StatusEffect_GetAllSeverity";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 36;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140C87240;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Overrides the current duration of the given effect handle";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity ent, int effectHandle, float newDuration";
        entry.m_pszScriptName = "StatusEffect_SetDuration";
        entry.m_pszFunction = "Script_StatusEffect_SetDuration";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140C871A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Pauses or unpauses a status effect given its handle (return value of StatusEffect_AddTimed or StatusEffect_AddEndless).";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity ent, int effectHandle, bool pauseState";
        entry.m_pszScriptName = "StatusEffect_SetPauseState";
        entry.m_pszFunction = "Script_StatusEffect_SetPauseState";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(6);
        entry.m_pAdapter = (void*)&Callback_140C870E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Pauses or unpauses all status effects of a given type. Returns the number that were stopped.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect, bool pauseState";
        entry.m_pszScriptName = "StatusEffect_SetPauseStateForAllOfType";
        entry.m_pszFunction = "Script_StatusEffect_SetPauseStateForAllOfType";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(6);
        entry.m_pAdapter = (void*)&Callback_140C86FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Given a handle to a status effect, checks if it is paused";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity ent, int effectHandle";
        entry.m_pszScriptName = "StatusEffect_IsPaused";
        entry.m_pszFunction = "Script_StatusEffect_IsPaused";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C86DB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets the max severity of a given status effect type, ignoring paused status effects";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect";
        entry.m_pszScriptName = "StatusEffect_GetSeverity_IgnorePaused";
        entry.m_pszFunction = "Script_StatusEffect_GetSeverity_IgnorePaused";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C86CE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets the longest time remaining of a given status effect type, ignoring paused status effects";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "entity ent, int eStatusEffect";
        entry.m_pszScriptName = "StatusEffect_GetTimeRemaining_IgnorePaused";
        entry.m_pszFunction = "Script_StatusEffect_GetTimeRemaining_IgnorePaused";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C86C10;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
