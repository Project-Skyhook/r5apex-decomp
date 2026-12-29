// Server AI condition name-to-ID dictionary registration.
#include "tier0/platform.h"

namespace AIConditions
{
extern "C" void** g_ConditionMap_165DB0F00;
extern "C" const char* g_ConditionNames_165DB0F08[78];
extern "C" void InsertCondition_1401B4CB0(void*, const char*, const int&);

template<int id>
static FORCEINLINE void RegisterCondition(const char* name)
{
    void* map = *g_ConditionMap_165DB0F00;
    InsertCondition_1401B4CB0(map, name, id);
    g_ConditionNames_165DB0F08[id] = name;
}
}

// @decomp va=0x140ef4fb0 symbol=RegisterAIConditions status=cleaned name=CAI_Conditions::Register subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RegisterAIConditions()
{
    AIConditions::RegisterCondition<0>("COND_NONE");
    AIConditions::RegisterCondition<1>("COND_IN_PVS");
    AIConditions::RegisterCondition<2>("COND_IDLE_INTERRUPT");
    AIConditions::RegisterCondition<3>("COND_NO_PRIMARY_CLIP_AMMO");
    AIConditions::RegisterCondition<4>("COND_NO_PRIMARY_AMMO");
    AIConditions::RegisterCondition<5>("COND_SEE_FEAR");
    AIConditions::RegisterCondition<6>("COND_SEE_ENEMY");
    AIConditions::RegisterCondition<7>("COND_SEE_ENEMY_LKP");
    AIConditions::RegisterCondition<8>("COND_SEE_ENEMY_VERY_CLOSE");
    AIConditions::RegisterCondition<9>("COND_LOST_ENEMY");
    AIConditions::RegisterCondition<13>("COND_LOS_TO_ENEMY_LKP");
    AIConditions::RegisterCondition<14>("COND_CAN_SUPPRESS_ENEMY_LSP");
    AIConditions::RegisterCondition<10>("COND_ENEMY_OCCLUDED");
    AIConditions::RegisterCondition<11>("COND_FACING_ENEMY");
    AIConditions::RegisterCondition<12>("COND_NOT_FACING_ENEMY");
    AIConditions::RegisterCondition<15>("COND_LIGHT_DAMAGE");
    AIConditions::RegisterCondition<16>("COND_HEAVY_DAMAGE");
    AIConditions::RegisterCondition<17>("COND_REPEATED_DAMAGE");
    AIConditions::RegisterCondition<18>("COND_INTERRUPT_DAMAGE");
    AIConditions::RegisterCondition<19>("COND_NO_HEAVY_DAMAGE_INTERRUPT");
    AIConditions::RegisterCondition<20>("COND_CAN_RANGE_ATTACK1");
    AIConditions::RegisterCondition<21>("COND_CAN_RANGE_ATTACK2");
    AIConditions::RegisterCondition<22>("COND_CAN_MELEE_ATTACK1");
    AIConditions::RegisterCondition<23>("COND_CAN_MELEE_ATTACK2");
    AIConditions::RegisterCondition<24>("COND_NO_IDEAL_TOSS_ATTACK");
    AIConditions::RegisterCondition<25>("COND_CAN_SYNCED_MELEE_ATTACK");
    AIConditions::RegisterCondition<26>("COND_ANY_MELEE_ATTACK");
    AIConditions::RegisterCondition<27>("COND_PRESS_TO_INITIATE_SYNCED_MELEE_ATTACK");
    AIConditions::RegisterCondition<28>("COND_ATTACK_SLOT_AVAILABLE");
    AIConditions::RegisterCondition<29>("COND_PROVOKED");
    AIConditions::RegisterCondition<30>("COND_NEW_ENEMY");
    AIConditions::RegisterCondition<31>("COND_VERY_DIFFERENT_NEW_ENEMY");
    AIConditions::RegisterCondition<32>("COND_ENEMY_FACING_ME");
    AIConditions::RegisterCondition<33>("COND_ENEMY_AIMING_AT_ME");
    AIConditions::RegisterCondition<34>("COND_ENEMY_DEAD");
    AIConditions::RegisterCondition<35>("COND_ENEMY_UNREACHABLE");
    AIConditions::RegisterCondition<36>("COND_SHOOTING_COVER_HINT_COMPROMISED");
    AIConditions::RegisterCondition<37>("COND_TOO_CLOSE_FOR_SHOOTING_COVER");
    AIConditions::RegisterCondition<38>("COND_IN_DANGER");
    AIConditions::RegisterCondition<39>("COND_DEFENSIVE_PLACEMENT");
    AIConditions::RegisterCondition<40>("COND_SEE_PLAYER");
    AIConditions::RegisterCondition<41>("COND_LOST_PLAYER");
    AIConditions::RegisterCondition<42>("COND_TOO_CLOSE_TO_ATTACK");
    AIConditions::RegisterCondition<43>("COND_TOO_FAR_TO_ATTACK");
    AIConditions::RegisterCondition<44>("COND_WEAPON_HAS_LOS");
    AIConditions::RegisterCondition<45>("COND_WEAPON_BLOCKED_BY_FRIEND");
    AIConditions::RegisterCondition<46>("COND_WEAPON_PLAYER_IN_SPREAD");
    AIConditions::RegisterCondition<47>("COND_WEAPON_SIGHT_OCCLUDED");
    AIConditions::RegisterCondition<48>("COND_WEAPON_BLOCKED_TIMER");
    AIConditions::RegisterCondition<49>("COND_SWITCH_WEAPON_REQUEST");
    AIConditions::RegisterCondition<58>("COND_FLOATING_OFF_GROUND");
    AIConditions::RegisterCondition<59>("COND_NO_GROUND_ENTITY");
    AIConditions::RegisterCondition<50>("COND_GIVE_WAY");
    AIConditions::RegisterCondition<51>("COND_WAY_CLEAR");
    AIConditions::RegisterCondition<52>("COND_NEW_INVESTIGATE_SOUND");
    AIConditions::RegisterCondition<53>("COND_INSIDE_DANGEROUS_AREA");
    AIConditions::RegisterCondition<54>("COND_ATTEMPT_STRAFE_DODGE");
    AIConditions::RegisterCondition<55>("COND_HEAR_COMBAT");
    AIConditions::RegisterCondition<56>("COND_HEAR_PLAYER");
    AIConditions::RegisterCondition<57>("COND_HEAR_BULLET_IMPACT");
    AIConditions::RegisterCondition<60>("COND_PLAYER_PUSHING");
    AIConditions::RegisterCondition<61>("COND_NO_CUSTOM_INTERRUPTS");
    AIConditions::RegisterCondition<62>("COND_SQUAD_SEARCH");
    AIConditions::RegisterCondition<63>("COND_SQUAD_ENGAGE");
    AIConditions::RegisterCondition<64>("COND_SQUAD_TAKING_POSITION");
    AIConditions::RegisterCondition<65>("COND_REACT_JUMPED_OVER");
    AIConditions::RegisterCondition<66>("COND_REACT_CORPSE");
    AIConditions::RegisterCondition<67>("COND_REACT_CLOAK");
    AIConditions::RegisterCondition<68>("COND_REACT_SURPRISED");
    AIConditions::RegisterCondition<69>("COND_REACT_BULLET");
    AIConditions::RegisterCondition<70>("COND_REACT_FRIENDLY_PLAYER");
    AIConditions::RegisterCondition<71>("COND_PATH_INVOLVES_DANGEROUS_CLUSTER");
    AIConditions::RegisterCondition<72>("COND_TARGET_MOVED_FROM_MARK");
    AIConditions::RegisterCondition<73>("COND_FOUND_WAIT_POINT");
    AIConditions::RegisterCondition<74>("COND_FOLLOW_DELAY_EXPIRED");
    AIConditions::RegisterCondition<75>("COND_FOLLOW_TARGET_VISIBLE");
    AIConditions::RegisterCondition<76>("COND_FOLLOW_TARGET_NOT_VISIBLE");
    AIConditions::RegisterCondition<77>("COND_FOLLOW_WAIT_POINT_INVALID");
}
