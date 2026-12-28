#include "tier0/platform.h"
#include <intrin.h>
extern "C" void Register_140803C20(const char*, int, int);

extern "C" void Register_140B880E0(const char*, int, int);

namespace
{
template<void (*Register)(const char*, int, int)>
static FORCEINLINE void AddEvent(const char* name, unsigned index, unsigned flags)
{
    // Derive flags from the event ID when the difference fits a signed byte.
    unsigned id;
    _addcarry_u32(0, index, 0, &id);
    if (index > flags + 128 || flags > index + 127)
        Register(name, id, flags);
    else
        Register(name, id, id + (flags - index));
}

template<void (*Register)(const char*, int, int)>
static FORCEINLINE void RegisterEvents()
{
    AddEvent<Register>("AE_EMPTY", 0, 1);
    AddEvent<Register>("AE_NPC_LEFTFOOT", 1, 1);
    AddEvent<Register>("AE_NPC_RIGHTFOOT", 2, 1);
    AddEvent<Register>("AE_NPC_BODYDROP_LIGHT", 3, 1);
    AddEvent<Register>("AE_NPC_BODYDROP_HEAVY", 4, 1);
    AddEvent<Register>("AE_NPC_TOGGLE_ANIM_FOV", 5, 1);
    AddEvent<Register>("AE_NPC_PATH_ALIGN", 6, 1);
    AddEvent<Register>("AE_NPC_SET_MOVING", 7, 1);
    AddEvent<Register>("AE_NPC_ENEMY_ALIGN", 8, 1);
    AddEvent<Register>("AE_NPC_ENEMY_ALIGN_OFF", 9, 1);
    AddEvent<Register>("AE_NPC_START_ADJUST_POS", 10, 1);
    AddEvent<Register>("AE_NPC_TRAVERSE_WALL_ALIGN", 11, 1);
    AddEvent<Register>("AE_NPC_WEAPON_SET_ACTIVITY", 12, 1);
    AddEvent<Register>("AE_NPC_SWITCH_WEAPON", 13, 1);
    AddEvent<Register>("AE_NPC_SHOOT_OVERLAY_ON", 14, 1);
    AddEvent<Register>("AE_NPC_SHOOT_OVERLAY_OFF", 15, 1);
    AddEvent<Register>("AE_NPC_WEAPON_FIRE", 16, 25);
    AddEvent<Register>("AE_NPC_WEAPON_FIRE_ALTHAND", 17, 25);
    AddEvent<Register>("AE_NPC_WEAPON_DIRECTED_FIRE", 18, 17);
    AddEvent<Register>("AE_NPC_WEAPON_RELOAD", 19, 1);
    AddEvent<Register>("AE_NPC_DIE_ANY_DAMAGE_ON", 20, 1);
    AddEvent<Register>("AE_NPC_DIE_ANY_DAMAGE_OFF", 21, 1);
    AddEvent<Register>("AE_NPC_RAGDOLL_IMMEDIATE_ON", 22, 1);
    AddEvent<Register>("AE_NPC_RAGDOLL_IMMEDIATE_OFF", 23, 1);
    AddEvent<Register>("AE_NPC_TEST_ANIM_PATH_ENDPOS", 24, 1);
    AddEvent<Register>("AE_NPC_ALLOW_EXECUTE_ON", 25, 1);
    AddEvent<Register>("AE_NPC_ALLOW_EXECUTE_OFF", 26, 1);
    AddEvent<Register>("AE_NPC_ALLOW_GROUND_EXECUTE_ON", 27, 1);
    AddEvent<Register>("AE_NPC_ALLOW_GROUND_EXECUTE_OFF", 28, 1);
    AddEvent<Register>("AE_NPC_SYNCED_MELEE_DEATH", 29, 1);
    AddEvent<Register>("AE_NPC_SYNCED_MELEE_RAGDOLL_ON_INTERRUPT", 30, 1);
    AddEvent<Register>("AE_OFFHAND_BEGIN", 31, 1);
    AddEvent<Register>("AE_OFFHAND_END", 32, 1);
    AddEvent<Register>("AE_OFFHAND_ANIM_ON", 33, 17);
    AddEvent<Register>("AE_OFFHAND_ANIM_OFF", 34, 17);
    AddEvent<Register>("AE_CL_PLAYSOUND", 35, 16);
    AddEvent<Register>("AE_CL_PLAYSOUND_FOR_TYPE", 36, 16);
    AddEvent<Register>("AE_CL_PLAYSOUND_SPECTRE", 37, 16);
    AddEvent<Register>("AE_CL_PLAYSOUND_HUMAN", 38, 16);
    AddEvent<Register>("AE_SV_PLAYSOUND", 39, 1);
    AddEvent<Register>("AE_CL_STOPSOUND", 40, 16);
    AddEvent<Register>("AE_NPC_SET_STANCE", 41, 1);
    AddEvent<Register>("AE_NPC_SET_VIEW_OFFSET", 42, 1);
    AddEvent<Register>("AE_NPC_LOOKAT_ENEMY", 43, 1);
    AddEvent<Register>("AE_NPC_LOOKAT_PLAYER", 44, 1);
    AddEvent<Register>("AE_NPC_LOOKAT_ON", 45, 1);
    AddEvent<Register>("AE_NPC_LOOKAT_OFF", 46, 1);
    AddEvent<Register>("AE_NPC_UNRESTRICTED_DELTA_MOVE", 47, 1);
    AddEvent<Register>("AE_NPC_ADDGESTURE", 48, 1);
    AddEvent<Register>("AE_NPC_RESTARTGESTURE", 49, 1);
    AddEvent<Register>("AE_NPC_SCRIPTED_ALLOW_PAIN", 50, 1);
    AddEvent<Register>("AE_NO_PAIN", 51, 1);
    AddEvent<Register>("AE_NO_PAIN_OFF", 52, 1);
    AddEvent<Register>("AE_NO_GESTURE_PAIN", 53, 1);
    AddEvent<Register>("AE_NO_GESTURE_PAIN_OFF", 54, 1);
    AddEvent<Register>("AE_CL_DODGE_GROUND_EFFECT", 55, 16);
    AddEvent<Register>("AE_CL_CREATE_PARTICLE_EFFECT", 56, 16);
    AddEvent<Register>("AE_CL_STOP_PARTICLE_EFFECT", 57, 16);
    AddEvent<Register>("AE_CL_ADD_PARTICLE_EFFECT_CP", 58, 16);
    AddEvent<Register>("AE_CL_CREATE_PARTICLE_BRASS", 59, 16);
    AddEvent<Register>("AE_CL_CREATE_PARTICLE_EFFECT_TIMESCRUB", 60, 16);
    AddEvent<Register>("AE_NPC_WEAPON_FIRE_TIMESCRUB", 61, 25);
    AddEvent<Register>("AE_SET_INVULNERABLE", 62, 1);
    AddEvent<Register>("AE_CLEAR_INVULNERABLE", 63, 1);
    AddEvent<Register>("AE_RAGDOLL", 64, 1);
    AddEvent<Register>("AE_ENABLE_PLANTING", 65, 1);
    AddEvent<Register>("AE_ENABLE_COLLISION", 66, 1);
    AddEvent<Register>("AE_START_REF_CORRECTION", 67, 17);
    AddEvent<Register>("AE_LOCK_ANIM_DELTA_YAW", 68, 1);
    AddEvent<Register>("AE_ENABLE_BODYGROUP", 69, 17);
    AddEvent<Register>("AE_DISABLE_BODYGROUP", 70, 17);
    AddEvent<Register>("AE_BODYGROUP_SET_VALUE", 71, 17);
    AddEvent<Register>("AE_WPN_PRIMARYATTACK", 72, 17);
    AddEvent<Register>("AE_WPN_DROP", 73, 17);
    AddEvent<Register>("AE_WPN_DELETE", 74, 17);
    AddEvent<Register>("AE_WPN_FILLAMMO", 75, 17);
    AddEvent<Register>("AE_WPN_READYTOFIRE", 76, 17);
    AddEvent<Register>("AE_WPN_RECHAMBER", 77, 17);
    AddEvent<Register>("AE_WPN_RECHAMBER_MILESTONE_1", 78, 17);
    AddEvent<Register>("AE_WPN_RECHAMBER_MILESTONE_2", 79, 17);
    AddEvent<Register>("AE_WPN_RECHAMBER_MILESTONE_3", 80, 17);
    AddEvent<Register>("AE_WPN_TOSS_RELEASE", 81, 17);
    AddEvent<Register>("AE_WPN_RELOAD_MILESTONE_1", 82, 17);
    AddEvent<Register>("AE_WPN_RELOAD_MILESTONE_2", 83, 17);
    AddEvent<Register>("AE_WPN_RELOAD_MILESTONE_3", 84, 17);
    AddEvent<Register>("AE_WPN_RELOAD_MILESTONE_4", 85, 17);
    AddEvent<Register>("AE_WPN_RELOAD_MILESTONE_5", 86, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_LOOP_CANRESTART", 87, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_ENTER_LOOP", 88, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_LOOP_LOCK_FIRE", 89, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_REQUIRE_END_SEQUENCE", 90, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_END_SEQUENCE_DONE", 91, 17);
    AddEvent<Register>("AE_WPN_SEGMENTED_RELOAD_ADD_AMMO", 92, 17);
    AddEvent<Register>("AE_WPN_CLIPBODYGROUP_SHOW", 93, 17);
    AddEvent<Register>("AE_WPN_CLIPBODYGROUP_HIDE", 94, 17);
    AddEvent<Register>("AE_WPN_COOLDOWN_MILESTONE_1", 95, 17);
    AddEvent<Register>("AE_WPN_COOLDOWN_MILESTONE_2", 96, 17);
    AddEvent<Register>("AE_WPN_COOLDOWN_MILESTONE_3", 97, 17);
    AddEvent<Register>("AE_WPN_RUMBLE", 98, 17);
    AddEvent<Register>("AE_WPN_DETACH_FROM_HAND", 99, 17);
    AddEvent<Register>("AE_WPN_DETACH_FROM_ALTHAND", 100, 17);
    AddEvent<Register>("AE_WPN_ATTACH_TO_HAND", 101, 17);
    AddEvent<Register>("AE_WPN_ATTACH_TO_ALTHAND", 102, 17);
    AddEvent<Register>("AE_WPN_HIDE", 103, 17);
    AddEvent<Register>("AE_WPN_UNHIDE", 104, 17);
    AddEvent<Register>("AE_WPN_FIRE", 105, 17);
    AddEvent<Register>("AE_WPN_FIRE_ALTHAND", 106, 17);
    AddEvent<Register>("AE_PLAYER_ENTER_PHASE_SHIFT", 107, 17);
    AddEvent<Register>("AE_PLAYER_EXIT_PHASE_SHIFT", 108, 17);
    AddEvent<Register>("AE_NPC_CHARGE_HIT", 109, 1);
    AddEvent<Register>("AE_NPC_RADIUS_HIT", 110, 1);
    AddEvent<Register>("AE_ACTIVATE_VORTEX", 111, 1);
    AddEvent<Register>("AE_DEACTIVATE_VORTEX", 112, 1);
    AddEvent<Register>("AE_SCREEN_SHAKE", 113, 16);
    AddEvent<Register>("AE_GRENADE_THROW", 114, 1);
    AddEvent<Register>("AE_MELEE_ATTACK", 115, 17);
    AddEvent<Register>("AE_MELEE_HIT", 116, 17);
    AddEvent<Register>("AE_MELEE_KILLED", 117, 1);
    AddEvent<Register>("AE_RADIUS_DAMAGE_DEF", 118, 1);
    AddEvent<Register>("AE_SV_VSCRIPT_CALLBACK", 119, 1);
    AddEvent<Register>("AE_CL_VSCRIPT_CALLBACK", 120, 16);
    AddEvent<Register>("AE_CL_NEARCLIP_SET", 121, 16);
    AddEvent<Register>("AE_CL_NEARCLIP_CLEAR", 122, 16);
    AddEvent<Register>("AE_SV_FOV", 123, 1);
    AddEvent<Register>("AE_KNOCK_AWAY_PHYS_ENTS", 124, 1);
    AddEvent<Register>("AE_FOOTSTEP_L", 125, 17);
    AddEvent<Register>("AE_FOOTSTEP_R", 126, 17);
    AddEvent<Register>("AE_GROUND_CONTACT_L", 127, 16);
    AddEvent<Register>("AE_GROUND_CONTACT_R", 128, 16);
    AddEvent<Register>("AE_CL_START_COCKPIT_CLOSING", 129, 16);
    AddEvent<Register>("AE_CL_START_COCKPIT_OPENING", 130, 16);
    AddEvent<Register>("AE_CL_RUMBLE_PLAY_LOCAL", 131, 16);
    AddEvent<Register>("AE_CL_RUMBLE_PLAY_POSITION", 132, 16);
    AddEvent<Register>("AE_SV_CREATE_PROP", 133, 1);
    AddEvent<Register>("AE_SV_DESTROY_PROP", 134, 1);
    AddEvent<Register>("AE_CL_CREATE_PROP", 135, 16);
    AddEvent<Register>("AE_CL_DESTROY_PROP", 136, 16);
    AddEvent<Register>("AE_CL_SCRIPT_ANIM_WINDOW_BEGIN", 137, 16);
    AddEvent<Register>("AE_CL_SCRIPT_ANIM_WINDOW_END", 138, 16);
    AddEvent<Register>("AE_SV_SCRIPT_ANIM_WINDOW_BEGIN", 139, 1);
    AddEvent<Register>("AE_SV_SCRIPT_ANIM_WINDOW_END", 140, 1);
    AddEvent<Register>("AE_VM_EVENT_LAYER_DISABLE", 141, 17);
    AddEvent<Register>("AE_VM_EVENT_LAYER_ENABLE", 142, 17);
}
}

// @decomp va=0x140803d20 symbol=ClientAnimationEvents_RegisterAll status=cleaned name=sub_140803d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientAnimationEvents_RegisterAll()
{
    RegisterEvents<Register_140803C20>();
}

// @decomp va=0x140b881e0 symbol=ServerAnimationEvents_RegisterAll status=cleaned name=sub_140b881e0 subsys=particles
extern "C" DECOMP_NOINLINE void ServerAnimationEvents_RegisterAll()
{
    RegisterEvents<Register_140B880E0>();
}
