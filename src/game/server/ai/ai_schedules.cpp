// Server AI schedule name-to-ID dictionary registration.
#include "tier0/platform.h"

namespace AISchedules
{
extern "C" void** g_ScheduleMap_165DB0270;
extern "C" const char* g_ScheduleNames_165DB0278[130];
extern "C" void InsertSchedule_1401B4CB0(void*, const char*, const int&);

template<int id>
static FORCEINLINE void RegisterSchedule(const char* name)
{
    void* map = *g_ScheduleMap_165DB0270;
    InsertSchedule_1401B4CB0(map, name, id);
    g_ScheduleNames_165DB0278[id] = name;
}
}

// @decomp va=0x140ef7820 symbol=RegisterAISchedules status=cleaned name=CAI_Schedules::Register subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RegisterAISchedules()
{
    AISchedules::RegisterSchedule<0>("SCHED_NONE");
    AISchedules::RegisterSchedule<1>("SCHED_IDLE_STAND");
    AISchedules::RegisterSchedule<2>("SCHED_IDLE_WALK");
    AISchedules::RegisterSchedule<3>("SCHED_IDLE_WANDER");
    AISchedules::RegisterSchedule<4>("SCHED_ALERT_FACE");
    AISchedules::RegisterSchedule<5>("SCHED_ALERT_FACE_BESTSOUND");
    AISchedules::RegisterSchedule<6>("SCHED_ALERT_SCAN");
    AISchedules::RegisterSchedule<7>("SCHED_ALERT_AREA_CLEAR");
    AISchedules::RegisterSchedule<8>("SCHED_ALERT_STAND");
    AISchedules::RegisterSchedule<9>("SCHED_ALERT_WALK");
    AISchedules::RegisterSchedule<10>("SCHED_INVESTIGATE_SOUND");
    AISchedules::RegisterSchedule<11>("SCHED_INVESTIGATE_CORPSE");
    AISchedules::RegisterSchedule<12>("SCHED_COMBAT_FACE");
    AISchedules::RegisterSchedule<13>("SCHED_COMBAT_SWEEP");
    AISchedules::RegisterSchedule<14>("SCHED_COMBAT_WAIT");
    AISchedules::RegisterSchedule<15>("SCHED_WAIT_FACING_ENEMY");
    AISchedules::RegisterSchedule<16>("SCHED_STAND_UP");
    AISchedules::RegisterSchedule<17>("SCHED_CROUCH_DOWN");
    AISchedules::RegisterSchedule<18>("SCHED_COMBAT_STAND");
    AISchedules::RegisterSchedule<19>("SCHED_COMBAT_WALK");
    AISchedules::RegisterSchedule<20>("SCHED_PRESS_ATTACK");
    AISchedules::RegisterSchedule<21>("SCHED_CHASE_ENEMY");
    AISchedules::RegisterSchedule<22>("SCHED_CHASE_ENEMY_RANGE_ATTACKING");
    AISchedules::RegisterSchedule<23>("SCHED_CHARGE_ATTACK_RUN");
    AISchedules::RegisterSchedule<24>("SCHED_RAM_ATTACK");
    AISchedules::RegisterSchedule<25>("SCHED_VICTORY_DANCE");
    AISchedules::RegisterSchedule<26>("SCHED_BIG_FLINCH");
    AISchedules::RegisterSchedule<27>("SCHED_BACK_AWAY_FROM_ENEMY");
    AISchedules::RegisterSchedule<28>("SCHED_BACK_AWAY_FROM_SAVE_POSITION");
    AISchedules::RegisterSchedule<29>("SCHED_TAKE_COVER_FROM_ENEMY");
    AISchedules::RegisterSchedule<30>("SCHED_TAKE_COVER_FROM_BEST_SOUND");
    AISchedules::RegisterSchedule<31>("SCHED_FLEE_FROM_BEST_SOUND");
    AISchedules::RegisterSchedule<32>("SCHED_RUN_FROM_ENEMY");
    AISchedules::RegisterSchedule<33>("SCHED_DISPLACE_FROM_DANGEROUS_AREA");
    AISchedules::RegisterSchedule<34>("SCHED_MOVE_TO_ENEMY");
    AISchedules::RegisterSchedule<35>("SCHED_MOVE_TO_ENGAGEMENT_RANGE");
    AISchedules::RegisterSchedule<36>("SCHED_MOVE_TO_WEAPON_RANGE");
    AISchedules::RegisterSchedule<37>("SCHED_MOVE_TO_SQUAD_RANGE");
    AISchedules::RegisterSchedule<38>("SCHED_MOVE_TO_SQUAD_LEADER_GOAL");
    AISchedules::RegisterSchedule<39>("SCHED_MOVE_TO_SQUAD_ASSIGNED_NODE");
    AISchedules::RegisterSchedule<40>("SCHED_ESTABLISH_LINE_OF_FIRE");
    AISchedules::RegisterSchedule<41>("SCHED_MOVE_TO_HIGH_GROUND");
    AISchedules::RegisterSchedule<42>("SCHED_PREPARE_TO_SNIPE");
    AISchedules::RegisterSchedule<43>("SCHED_SNIPE_WAIT");
    AISchedules::RegisterSchedule<44>("SCHED_COWER");
    AISchedules::RegisterSchedule<45>("SCHED_MELEE_DISENGAGE");
    AISchedules::RegisterSchedule<46>("SCHED_DIRECTIONAL_MELEE");
    AISchedules::RegisterSchedule<47>("SCHED_MELEE_ATTACK1");
    AISchedules::RegisterSchedule<48>("SCHED_MELEE_CHARGE");
    AISchedules::RegisterSchedule<49>("SCHED_MELEE_ATTACK_WAIT");
    AISchedules::RegisterSchedule<50>("SCHED_RANGE_ATTACK_WAIT");
    AISchedules::RegisterSchedule<51>("SCHED_RANGE_ATTACK1_EVASIVE");
    AISchedules::RegisterSchedule<52>("SCHED_RANGE_ATTACK1");
    AISchedules::RegisterSchedule<53>("SCHED_RANGE_ATTACK2");
    AISchedules::RegisterSchedule<54>("SCHED_RANGE_ATTACK_TWITCH");
    AISchedules::RegisterSchedule<55>("SCHED_SPECIAL_ATTACK");
    AISchedules::RegisterSchedule<56>("SCHED_THROW_GRENADE");
    AISchedules::RegisterSchedule<57>("SCHED_RODEO_ATTACK");
    AISchedules::RegisterSchedule<58>("SCHED_HIDE_AND_RELOAD");
    AISchedules::RegisterSchedule<59>("SCHED_RELOAD");
    AISchedules::RegisterSchedule<60>("SCHED_AMBUSH");
    AISchedules::RegisterSchedule<61>("SCHED_DIE");
    AISchedules::RegisterSchedule<62>("SCHED_DIE_RAGDOLL");
    AISchedules::RegisterSchedule<63>("SCHED_AISCRIPT");
    AISchedules::RegisterSchedule<64>("SCHED_WAIT_FOR_SCRIPT_ANIM_END");
    AISchedules::RegisterSchedule<65>("SCHED_WAIT_FOR_SYNCED_MELEE_ANIM_END");
    AISchedules::RegisterSchedule<66>("SCHED_PRESS_TO_INITIATE_SYNCED_MELEE_ATTACK");
    AISchedules::RegisterSchedule<67>("SCHED_SWITCH_TO_PENDING_WEAPON");
    AISchedules::RegisterSchedule<68>("SCHED_MOVE_AWAY");
    AISchedules::RegisterSchedule<69>("SCHED_MOVE_AWAY_FAIL");
    AISchedules::RegisterSchedule<70>("SCHED_MOVE_AWAY_END");
    AISchedules::RegisterSchedule<71>("SCHED_FORCED_GO");
    AISchedules::RegisterSchedule<72>("SCHED_FORCED_GO_RUN");
    AISchedules::RegisterSchedule<73>("SCHED_PATROL_PATH");
    AISchedules::RegisterSchedule<74>("SCHED_PATROL_RUN");
    AISchedules::RegisterSchedule<77>("SCHED_FAIL");
    AISchedules::RegisterSchedule<78>("SCHED_FAIL_NOSTOP");
    AISchedules::RegisterSchedule<75>("SCHED_FALL_TO_GROUND");
    AISchedules::RegisterSchedule<76>("SCHED_FALL_RECOVERY");
    AISchedules::RegisterSchedule<79>("SCHED_DODGE_USE_DANGEROUS_AREA");
    AISchedules::RegisterSchedule<80>("SCHED_DODGE_FORWARD");
    AISchedules::RegisterSchedule<81>("SCHED_DODGE_BACKWARD");
    AISchedules::RegisterSchedule<82>("SCHED_DODGE");
    AISchedules::RegisterSchedule<83>("SCHED_DODGE_PATH");
    AISchedules::RegisterSchedule<84>("SCHED_STRAFE_DODGE");
    AISchedules::RegisterSchedule<85>("SCHED_STRAFE_DODGE_PATH");
    AISchedules::RegisterSchedule<86>("SCHED_FREE_JUMP");
    AISchedules::RegisterSchedule<87>("SCHED_CIRCLE_STRAFE");
    AISchedules::RegisterSchedule<88>("SCHED_ATTACK_RUN");
    AISchedules::RegisterSchedule<89>("SCHED_SLEEP");
    AISchedules::RegisterSchedule<90>("SCHED_TITAN_MOVE_TO_DEFENSIVE_PLACMENT");
    AISchedules::RegisterSchedule<91>("SCHED_REACT_JUMPED_OVER");
    AISchedules::RegisterSchedule<92>("SCHED_REACT_CLOAK_APPEAR");
    AISchedules::RegisterSchedule<93>("SCHED_REACT_CLOAK_DISAPPEAR");
    AISchedules::RegisterSchedule<94>("SCHED_REACT_SURPRISED");
    AISchedules::RegisterSchedule<95>("SCHED_REACT_BULLET");
    AISchedules::RegisterSchedule<96>("SCHED_SIGNAL_ACKNOWLEDGE");
    AISchedules::RegisterSchedule<97>("SCHED_SIGNAL_SALUTE");
    AISchedules::RegisterSchedule<98>("SCHED_SIGNAL_FORWARD");
    AISchedules::RegisterSchedule<99>("SCHED_SIGNAL_TAUNT");
    AISchedules::RegisterSchedule<100>("SCHED_SIGNAL_ENRAGE");
    AISchedules::RegisterSchedule<101>("SCHED_KNOCK_AWAY_PHYS_ENTS");
    AISchedules::RegisterSchedule<102>("SCHED_DANGEROUS_CLUSTER_STANDOFF");
    AISchedules::RegisterSchedule<103>("SCHED_MOVE_TO_SHOOTING_COVER");
    AISchedules::RegisterSchedule<104>("SCHED_IDLE_INSIDE_SHOOTING_COVER");
    AISchedules::RegisterSchedule<105>("SCHED_CHECK_INSIDE_SHOOTING_COVER");
    AISchedules::RegisterSchedule<106>("SCHED_ADVANCE_FROM_SHOOTING_COVER");
    AISchedules::RegisterSchedule<107>("SCHED_RETREAT_TO_SHOOTING_COVER");
    AISchedules::RegisterSchedule<108>("SCHED_GRENADE_FROM_SHOOTING_COVER");
    AISchedules::RegisterSchedule<109>("SCHED_GRENADE_ADVANCE_FROM_SHOOTING_COVER");
    AISchedules::RegisterSchedule<110>("SCHED_WAIT_WHILE_ADVANCED_FROM_SHOOTING_COVER");
    AISchedules::RegisterSchedule<111>("SCHED_MOVE_TO_BATTLE_LOCATION");
    AISchedules::RegisterSchedule<112>("SCHED_GRAPPLED");
    AISchedules::RegisterSchedule<113>("SCHED_FIND_THROWABLE_OBJECT");
    AISchedules::RegisterSchedule<114>("SCHED_BLOCK_DAMAGE");
    AISchedules::RegisterSchedule<115>("SCHED_FOLLOWER_MOVE_AWAY_FAIL");
    AISchedules::RegisterSchedule<116>("SCHED_FOLLOWER_MOVE_AWAY_END");
    AISchedules::RegisterSchedule<117>("SCHED_FOLLOW");
    AISchedules::RegisterSchedule<118>("SCHED_FOLLOW_NO_INTERRUPT");
    AISchedules::RegisterSchedule<119>("SCHED_FOLLOWER_IDLE_STAND");
    AISchedules::RegisterSchedule<120>("SCHED_FACE_FOLLOW_TARGET");
    AISchedules::RegisterSchedule<121>("SCHED_FOLLOWER_GO_TO_WAIT_POINT");
    AISchedules::RegisterSchedule<122>("SCHED_FOLLOWER_GO_TO_WAIT_POINT_FAIL");
    AISchedules::RegisterSchedule<123>("SCHED_FOLLOWER_STAND_AT_WAIT_POINT");
    AISchedules::RegisterSchedule<124>("SCHED_FOLLOWER_COMBAT_FACE");
    AISchedules::RegisterSchedule<125>("SCHED_FOLLOWER_COVER_IDLE");
    AISchedules::RegisterSchedule<126>("SCHED_MOVE_TO_ASSAULT_POINT");
    AISchedules::RegisterSchedule<127>("SCHED_WALK_TO_ASSAULT_POINT");
    AISchedules::RegisterSchedule<128>("SCHED_AT_ASSAULT_POINT");
    AISchedules::RegisterSchedule<129>("SCHED_ASSAULT_MOVE_AWAY");
}
