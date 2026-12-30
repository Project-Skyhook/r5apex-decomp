// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel function registration for PlayerMelee lunge and cone-visibility traces.
#include "tier0/platform.h"
#include "vscript/script_registration.h"

namespace CombatScript
{
extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Callback_140A1D3B0();
extern "C" void Callback_140A1AD60();
extern "C" void Callback_140A1ADA0();
extern "C" void Callback_140A1D300();
}

// @decomp va=0x1409dd1a0 symbol=PlayerMelee_RegisterScriptFunctions_1409DD1A0 status=cleaned name=PlayerMelee_RegisterScriptFunctions_1409DD1A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayerMelee_RegisterScriptFunctions_1409DD1A0(void* vm)
{
    using namespace CombatScript;
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_nReturnType = 13;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Do a lunge cone trace returning the target closest to center of screen";
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "entity player, entity meleeWeapon, int callback";
        entry.m_pszScriptName = "PlayerMelee_LungeConeTrace";
        entry.m_pszFunction = "PlayerMelee_LungeConeTrace";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140A1D3B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_b28 = 0;
        entry.m_pszDescription = "Returns an array of entities that are inside a cone and visible to the player";
        entry.m_pszReturnType = "array< VisibleEntityInCone >";
        entry.m_pszArgTypes = "entity playerTitan, entity meleeWeapon";
        entry.m_pszScriptName = "PlayerMelee_FindVisibleEntitiesInCone";
        entry.m_pszFunction = "SHARED_SCRIPT( PlayerMelee_FindVisibleEntitiesInCone )";
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140A1AD60;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_b28 = 0;
        entry.m_pszDescription = "Do a trace for potential melee targets in front of player. Returns a table with keys 'entity' and 'position', which is the hit entity and position";
        entry.m_pszReturnType = "table";
        entry.m_pszArgTypes = "entity player, float range, bool functionref( entity attacker, entity target ) isValidTargetFunc";
        entry.m_pszScriptName = "PlayerMelee_AttackTrace";
        entry.m_pszFunction = "SHARED_SCRIPT( Script_PlayerMelee_AttackTrace )";
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140A1ADA0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::StaticBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Casts a slightly smaller version of the player's bounding box to see if they can reach target";
        entry.m_pszScriptName = "PlayerMelee_IsExecutionReachable";
        entry.m_pszFunction = "Client_Script_PlayerMelee_IsExecutionReachable";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_140A1D300;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }

    Constant_1410572A0(vm, "LUNGE_IGNORE", 0);
    Constant_1410572A0(vm, "LUNGE_FORWARD", 1);
    Constant_1410572A0(vm, "LUNGE_STOP", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_NONE", 0);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_KICK_ATTACK", 1);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EVISCERATE_ATTACK", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION_PREDICTED", 3);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION", 4);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_MELEE_JAB", 5);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_DASH_PUNCH", 6);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION_PREDICTED", 7);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION", 8);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_EXECUTION_TARGET", 33);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_ATTACK_TARGET", 34);
}
