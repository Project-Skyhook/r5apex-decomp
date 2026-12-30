// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine audio/script layer: registers Miles sound emission script bindings.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace AudioScript
{
extern "C" void* g_Script_14D4EA680;
extern "C" void Callback_141045480();
extern "C" void CallbackNoSave_141045480();
extern "C" void Callback_1410453A0();
extern "C" void Callback_1410452A0();
extern "C" void Callback_1410451A0();
extern "C" void Callback_1410450C0();
extern "C" void Callback_141044FE0();
extern "C" void Callback_1410446A0();
extern "C" void Callback_141044F00();
extern "C" void Callback_141044E20();
extern "C" void Callback_141044DB0();
extern "C" void Callback_141044D40();
extern "C" void Callback_141044CF0();
extern "C" void Callback_141044C70();
extern "C" void Callback_141044B90();
extern "C" void Callback_141044A90();
extern "C" void Callback_1410449B0();
extern "C" void Callback_1410448D0();
extern "C" void Callback_1410447D0();
extern "C" void Callback_141044740();
extern "C" void Callback_1410446E0();
}

// @decomp va=0x141042340 symbol=Miles_RegisterSoundFunctions_141042340 status=cleaned name=Miles_RegisterSoundFunctions subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RegisterSoundFunctions_141042340()
{
    using namespace AudioScript;
    void* vm = g_Script_14D4EA680;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays a given sound on the given entity.";
        entry.m_pszScriptName = "EmitSoundOnEntity";
        entry.m_pszFunction = "ScriptEmitSoundOnEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141045480;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays a given sound on the given entity. Doesn't save sound";
        entry.m_pszScriptName = "EmitSoundOnEntityNoSave";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityNoSave";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&CallbackNoSave_141045480;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays the given sound on the given entity after a given number of seconds.";
        entry.m_pszScriptName = "EmitSoundOnEntityAfterDelay";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityAfterDelay";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1410453A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays the given sound on the given entity only to a given player, seeking the given number of seconds into it.";
        entry.m_pszScriptName = "EmitSoundOnEntityOnlyToPlayerWithSeek";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityOnlyToPlayerWithSeek";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1410452A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays the given sound on the given entity except to a given player, seeking the given number of seconds into it.";
        entry.m_pszScriptName = "EmitSoundOnEntityExceptToPlayerWithSeek";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityExceptToPlayerWithSeek";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1410451A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays a given sound on the given entity only for one team.";
        entry.m_pszScriptName = "EmitSoundOnEntityToTeam";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityToTeam";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_1410450C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Plays a given sound on the given entity only for enemies of the given team.";
        entry.m_pszScriptName = "EmitSoundOnEntityToEnemies";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityToEnemies";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_141044FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_b28 = 0;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "float";
        entry.m_nFlags = 0;
        entry.m_pszArgTypes = "int teamNumber, vector position, string soundName, entity realmsEntity = null";
        entry.m_pszScriptName = "EmitSoundAtPosition";
        entry.m_pszFunction = "ScriptEmitSoundAtPosition";
        entry.m_pAdapter = (void*)&Callback_1410446A0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound in the world only to a given player.";
        entry.m_pszScriptName = "EmitSoundAtPositionOnlyToPlayer";
        entry.m_pszFunction = "ScriptEmitSoundAtPositionOnlyToPlayer";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound in the world for everyone except to a specific player.";
        entry.m_pszScriptName = "EmitSoundAtPositionExceptToPlayer";
        entry.m_pszFunction = "ScriptEmitSoundAtPositionExceptToPlayer";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Stops any instances of a certain sound playing on the given entity.";
        entry.m_pszScriptName = "StopSoundOnEntity";
        entry.m_pszFunction = "ScriptStopSoundOnEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044DB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sends a preset signal to any instances of a certain sound playing on the given entity.";
        entry.m_pszScriptName = "SignalSoundOnEntity";
        entry.m_pszFunction = "ScriptSignalSoundOnEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Stops any instances of a certain sound playing very near the given position.";
        entry.m_pszScriptName = "StopSoundAtPosition";
        entry.m_pszFunction = "ScriptStopSoundAtPosition";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044CF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Fades out a sound over time.";
        entry.m_pszScriptName = "FadeOutSoundOnEntity";
        entry.m_pszFunction = "ScriptFadeOutSoundOnEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_141044C70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound on an entity only to a given player.";
        entry.m_pszScriptName = "EmitSoundOnEntityOnlyToPlayer";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityOnlyToPlayer";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044B90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound on an entity only to a given player with a fade in time.";
        entry.m_pszScriptName = "EmitSoundOnEntityOnlyToPlayerWithFadeIn";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityOnlyToPlayerWithFadeIn";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(4);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_141044A90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound for everyone except for a specific player.";
        entry.m_pszScriptName = "EmitSoundOnEntityExceptToPlayer";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityExceptToPlayer";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_1410449B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Play a sound for everyone except for a specific player.  Use this version if the player is not hearing a predicted version, but rather a different sound entirely.";
        entry.m_pszScriptName = "EmitSoundOnEntityExceptToPlayerNotPredicted";
        entry.m_pszFunction = "ScriptEmitSoundOnEntityExceptToPlayerNotPredicted";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_1410448D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns whether the given alias exists.";
        entry.m_pszScriptName = "DoesAliasExist";
        entry.m_pszFunction = "ScriptDoesAliasExist_Server";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_1410447D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns int which is ORed together SOUNDTAG_* values for this sound (from scripts/audio/metadata_tags.rson)";
        entry.m_pszScriptName = "GetSoundTags";
        entry.m_pszFunction = "ScriptGetSoundTags";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(34);
        entry.m_pAdapter = (void*)&Callback_141044740;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Specifies a player-shift offset to a location to also test sound radii against. (0 0 0 is disabled)";
        entry.m_pszScriptName = "SetRapidShiftOffset";
        entry.m_pszFunction = "ScriptSetRapidShiftOffset";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(3);
        entry.m_pAdapter = (void*)&Callback_1410446E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
