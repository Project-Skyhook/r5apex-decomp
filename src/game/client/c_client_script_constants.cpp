// @decomp-flags /GA
// Client Squirrel script constant and damage-flag registration.
#include "tier0/platform.h"

// ===========================================================================
namespace ClientScriptConstants
{
struct CSquirrelVM
{
    void* m_pad00;
    void* m_hVM;        // +0x08
    u8    m_pad10[0x28];
    u32   m_nContext;   // +0x38
};

struct UtlStrVec
{
    const char** m_pMemory; // +0x00
    u8           m_pad08[0x10];
    s32          m_Size;    // +0x18
};
} // namespace ClientScriptConstants

namespace ClientScriptConstants
{

extern "C"
{
    extern u32 g_ConstCtx_16859D65C;
    extern const char* g_ConstNames_14131B100[];
    extern UtlStrVec g_ConstVec_160697A30;

    void sq_pushroottable_141063730(void* hVM);
    void sq_const_helper_1408DFAE0(u16 id, void* hVM, s32 val);
    void sq_reg_1408A35E0(CSquirrelVM* vm);
    void sq_reg_14089C690(CSquirrelVM* vm);
    void sq_reg_140C73CB0(CSquirrelVM* vm);
    void sq_reg_140C06C20(CSquirrelVM* vm);
    void sq_reg_1408E35C0(CSquirrelVM* vm);
    void sq_helper_1404473A0(void* hVM);
    void sq_pushstring_141061A50(void* hVM, const char* s, int len);
    void sq_pushinteger_141061C70(void* hVM, int val);
    void sq_newslot_141064250(void* hVM, int idx, int isStatic);
    void sq_pop_1410A2700(void* hVM);
}

static FORCEINLINE void RegConst(void* hVM, const char* name, int val)
{
    sq_pushstring_141061A50(hVM, name, -1);
    sq_pushinteger_141061C70(hVM, val);
    sq_newslot_141064250(hVM, -3, 0);
}

// @decomp va=0x1408bd7c0 symbol=RegisterScriptConstants_1408BD7C0 status=cleaned name=Client_RegisterScriptConstants subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterScriptConstants_1408BD7C0(CSquirrelVM* vm)
{
    void* hVM = vm->m_hVM;
    sq_pushroottable_141063730(hVM);
    if (vm->m_nContext <= 1)
    {
        sq_const_helper_1408DFAE0(0x90, hVM, g_ConstCtx_16859D65C);
        sq_const_helper_1408DFAE0(0x92, hVM, 8);
        sq_reg_1408A35E0(vm);
        sq_reg_14089C690(vm);
        sq_reg_140C73CB0(vm);
        sq_reg_140C06C20(vm);
    }
    sq_reg_1408E35C0(vm);
    RegConst(hVM, "TRACE_CONTENTS_OPERATOR_FLOOR", 262144);
    RegConst(hVM, "TRACE_MASK_SOLID", 33571339);
    RegConst(hVM, "TRACE_MASK_PLAYERSOLID", 33636363);
    RegConst(hVM, "TRACE_MASK_TITANSOLID", 35667979);
    RegConst(hVM, "TRACE_MASK_NPCSOLID", 33701899);
    RegConst(hVM, "TRACE_MASK_NPCFLUID", 33701891);
    RegConst(hVM, "TRACE_MASK_SOLID_BRUSHONLY", 16907);
    RegConst(hVM, "TRACE_MASK_PLAYERSOLID_BRUSHONLY", 81931);
    RegConst(hVM, "TRACE_MASK_NPCSOLID_BRUSHONLY", 147467);
    RegConst(hVM, "TRACE_MASK_WATER", 48);
    RegConst(hVM, "TRACE_MASK_OPAQUE", 16513);
    RegConst(hVM, "TRACE_MASK_OPAQUE_AND_NPCS", 33570945);
    RegConst(hVM, "TRACE_MASK_BLOCKLOS", 540801);
    RegConst(hVM, "TRACE_MASK_BLOCKLOS_AND_NPCS", 34095233);
    RegConst(hVM, "TRACE_MASK_VISIBLE", 24705);
    RegConst(hVM, "TRACE_MASK_VISIBLE_AND_NPCS", 33579137);
    RegConst(hVM, "TRACE_MASK_SHOT", 1178615859);
    RegConst(hVM, "TRACE_MASK_SHOT_BRUSHONLY", 71319603);
    RegConst(hVM, "TRACE_MASK_GRENADE", 1178615819);
    RegConst(hVM, "TRACE_MASK_SHOT_HULL", 104873995);
    RegConst(hVM, "TRACE_MASK_NPCWORLDSTATIC", 131083);
    RegConst(hVM, "TRACE_COLLISION_GROUP_NONE", 0);
    RegConst(hVM, "TRACE_COLLISION_GROUP_DEBRIS", 1);
    RegConst(hVM, "TRACE_COLLISION_GROUP_DEBRIS_TRIGGER", 2);
    RegConst(hVM, "TRACE_COLLISION_GROUP_PLAYER", 6);
    RegConst(hVM, "TRACE_COLLISION_GROUP_BREAKABLE_GLASS", 7);
    RegConst(hVM, "TRACE_COLLISION_GROUP_NPC", 9);
    RegConst(hVM, "TRACE_COLLISION_GROUP_BLOCK_WEAPONS", 19);
    RegConst(hVM, "TRACE_COLLISION_GROUP_BLOCK_WEAPONS_AND_PHYSICS", 20);
    RegConst(hVM, "TRACE_COLLISION_GROUP_WEAPON", 13);
    RegConst(hVM, "TRACE_COLLISION_GROUP_PROJECTILE", 15);
    RegConst(hVM, "TRACE_COLLISION_GROUP_BREAKABLE_GLASS", 7);
    RegConst(hVM, "CONTENTS_EMPTY", 0);
    RegConst(hVM, "CONTENTS_SOLID", 1);
    RegConst(hVM, "CONTENTS_WINDOW", 2);
    RegConst(hVM, "CONTENTS_AUX", 4);
    RegConst(hVM, "CONTENTS_GRATE", 8);
    RegConst(hVM, "CONTENTS_SLIME", 16);
    RegConst(hVM, "CONTENTS_WATER", 32);
    RegConst(hVM, "CONTENTS_WINDOW_NOCOLLIDE", 64);
    RegConst(hVM, "CONTENTS_OPAQUE", 128);
    RegConst(hVM, "CONTENTS_TESTFOGVOLUME", 256);
    RegConst(hVM, "CONTENTS_PHYSICSCLIP", 512);
    RegConst(hVM, "CONTENTS_NOGRAPPLE", 2048);
    RegConst(hVM, "CONTENTS_IGNORE_NODRAW_OPAQUE", 8192);
    RegConst(hVM, "CONTENTS_MOVEABLE", 16384);
    RegConst(hVM, "CONTENTS_TEST_SOLID_BODY_SHOT", 32768);
    RegConst(hVM, "CONTENTS_PLAYERCLIP", 65536);
    RegConst(hVM, "CONTENTS_MONSTERCLIP", 131072);
    RegConst(hVM, "CONTENTS_OPERATOR_FLOOR", 262144);
    RegConst(hVM, "CONTENTS_BLOCKLOS", 524288);
    RegConst(hVM, "CONTENTS_NOCLIMB", 1048576);
    RegConst(hVM, "CONTENTS_TITANCLIP", 2097152);
    RegConst(hVM, "CONTENTS_BULLETCLIP", 4194304);
    RegConst(hVM, "CONTENTS_OPERATORCLIP", 8388608);
    RegConst(hVM, "CONTENTS_NOAIRDROP", 16777216);
    RegConst(hVM, "CONTENTS_MONSTER", 33554432);
    RegConst(hVM, "CONTENTS_DEBRIS", 67108864);
    RegConst(hVM, "CONTENTS_DETAIL", 134217728);
    RegConst(hVM, "CONTENTS_BLOCK_PING", 536870912);
    RegConst(hVM, "CONTENTS_TRANSLUCENT", 268435456);
    RegConst(hVM, "CONTENTS_HITBOX", 1073741824);
    RegConst(hVM, "CONTENTS_OCCLUDESOUND", 4096);
    RegConst(hVM, "CONTENTS_SOUNDTRIGGER", 1024);
    RegConst(hVM, "PTF_NONE", 0);
    RegConst(hVM, "PTF_ADDS_MODS", 1);
    RegConst(hVM, "PTF_NO_DMG_ON_PASS_THROUGH", 2);
    sq_helper_1404473A0(hVM);
    RegConst(hVM, "HITGROUP_INVALID", -1);
    RegConst(hVM, "HITGROUP_GENERIC", 0);
    RegConst(hVM, "HITGROUP_HEAD", 1);
    RegConst(hVM, "HITGROUP_CHEST", 2);
    RegConst(hVM, "HITGROUP_STOMACH", 3);
    RegConst(hVM, "HITGROUP_LEFTARM", 4);
    RegConst(hVM, "HITGROUP_RIGHTARM", 5);
    RegConst(hVM, "HITGROUP_LEFTLEG", 6);
    RegConst(hVM, "HITGROUP_RIGHTLEG", 7);
    RegConst(hVM, "HITGROUP_GEAR", 8);
    RegConst(hVM, "HITGROUP_COUNT", 9);
    RegConst(hVM, "ENTITY_VISIBLE_TO_NOBODY", 0);
    RegConst(hVM, "ENTITY_VISIBLE_TO_OWNER", 1);
    RegConst(hVM, "ENTITY_VISIBLE_TO_FRIENDLY", 2);
    RegConst(hVM, "ENTITY_VISIBLE_TO_ENEMY", 4);
    RegConst(hVM, "ENTITY_VISIBLE_EXCLUDE_PARENT_PLAYER", 8);
    RegConst(hVM, "ENTITY_VISIBLE_ONLY_PARENT_PLAYER", 16);
    RegConst(hVM, "ENTITY_VISIBLE_TO_EVERYONE", 7);
    RegConst(hVM, "ENTITY_ID_LIGHTS_DISABLED", 32);
    RegConst(hVM, "LIFE_ALIVE", 0);
    RegConst(hVM, "LIFE_DYING", 1);
    RegConst(hVM, "LIFE_DEAD", 2);
    RegConst(hVM, "LIFE_DISCARDBODY", 3);
    RegConst(hVM, "LIFE_INVALID", 4);
    RegConst(hVM, "AIC_HUMAN", 0);
    RegConst(hVM, "AIC_MARVIN", 1);
    RegConst(hVM, "AIC_TITAN", 2);
    RegConst(hVM, "AIC_TITAN_BUDDY", 3);
    RegConst(hVM, "AIC_FLYING_DRONE", 4);
    RegConst(hVM, "AIC_FRAG_DRONE", 5);
    RegConst(hVM, "AIC_SPECTRE", 6);
    RegConst(hVM, "AIC_STALKER", 7);
    RegConst(hVM, "AIC_STALKER_CRAWLING", 8);
    RegConst(hVM, "AIC_TURRET", 9);
    RegConst(hVM, "AIC_SMALL_TURRET", 10);
    RegConst(hVM, "AIC_VEHICLE", 11);
    RegConst(hVM, "AIC_PROWLER", 12);
    RegConst(hVM, "AIC_GOLIATH", 13);
    RegConst(hVM, "AIC_SUPER_SPECTRE", 14);
    RegConst(hVM, "AIC_PILOT", 15);
    RegConst(hVM, "AIC_SOLDIER_INFECTED", 16);
    RegConst(hVM, "AIC_SPIDER", 17);
    RegConst(hVM, "AIC_DUMMIE", 18);
    RegConst(hVM, "AIC_OTHER", 19);
    RegConst(hVM, "AIC_COUNT", 20);
    RegConst(hVM, "TEAM_ANY", -1);
    RegConst(hVM, "TEAM_INVALID", -1);
    RegConst(hVM, "TEAM_UNASSIGNED", 0);
    RegConst(hVM, "TEAM_SPECTATOR", 1);
    RegConst(hVM, "TEAM_IMC", 2);
    RegConst(hVM, "TEAM_MILITIA", 3);
    RegConst(hVM, "TEAM_NPC_FRIENDLY_TO_PLAYERS", 101);
    RegConst(hVM, "TEAM_NPC_HOSTILE_TO_ALL", 102);
    RegConst(hVM, "TEAM_MULTITEAM_FIRST", 2);
    RegConst(hVM, "TEAM_MULTITEAM_LAST", 127);
    RegConst(hVM, "ABSOLUTE_MAX_TEAMS", 128);
    RegConst(hVM, "DMG_CRUSH", 1);
    RegConst(hVM, "DMG_BULLET", 2);
    RegConst(hVM, "DMG_BURN", 8);
    RegConst(hVM, "DMG_FALL", 16);
    RegConst(hVM, "DMG_BLAST", 32);
    RegConst(hVM, "DMG_NO_NPC_SOUND_EVENT", 64);
    RegConst(hVM, "DMG_SKEW_FORCE_UPWARD", 128);
    RegConst(hVM, "DMG_PREVENT_PHYSICS_FORCE", 1024);
    RegConst(hVM, "DMG_REMOVENORAGDOLL", 2097152);
    RegConst(hVM, "DMG_MELEE_ATTACK", 536870912);
    RegConst(hVM, "DMG_MELEE_EXECUTION", 1073741824);
    RegConst(hVM, "SF_ABSORB_BULLETS", 1);
    RegConst(hVM, "SF_BLOCK_OWNER_WEAPON", 2);
    RegConst(hVM, "SF_BLOCK_NPC_WEAPON_LOF", 4);
    RegConst(hVM, "SF_ABSORB_CYLINDER", 8);
    RegConst(hVM, "SF_CENTERED_CYLINDER", 16);
    RegConst(hVM, "SF_WEAPON_START_CONSTRAINED", 1);
    RegConst(hVM, "SF_WEAPON_NO_PLAYER_PICKUP", 2);
    RegConst(hVM, "SF_WEAPON_INIT_PHYSICS", 4);
    RegConst(hVM, "SF_WEAPON_DISCARDED", 8);
    RegConst(hVM, "SF_WEAPON_DELETE_AFTER_TIMEOUT", 16);
    RegConst(hVM, "SF_INFOTARGET_TRANSMIT_TO_CLIENT", 1);
    RegConst(hVM, "SF_INFOTARGET_ALWAYS_TRANSMIT_TO_CLIENT", 2);
    RegConst(hVM, "VIS_CONE_ENTS_TEST_HITBOXES", 1);
    RegConst(hVM, "VIS_CONE_ENTS_IGNORE_VORTEX", 2);
    RegConst(hVM, "VIS_CONE_ENTS_CHECK_SOLID_BODY_HIT", 4);
    RegConst(hVM, "VIS_CONE_ENTS_APPOX_CLOSEST_HITBOX", 8);
    RegConst(hVM, "VIS_CONE_RETURN_HIT_VORTEX", 16);
    RegConst(hVM, "ARMORTYPE_NORMAL", 0);
    RegConst(hVM, "ARMORTYPE_HEAVY", 1);
    RegConst(hVM, "OBS_MODE_NONE", 0);
    RegConst(hVM, "OBS_MODE_DEATHCAM", 1);
    RegConst(hVM, "OBS_MODE_IN_EYE_SIMPLE", 4);
    RegConst(hVM, "OBS_MODE_STATIC", 2);
    RegConst(hVM, "OBS_MODE_STATIC_LOCKED", 3);
    RegConst(hVM, "OBS_MODE_IN_EYE", 5);
    RegConst(hVM, "OBS_MODE_CHASE", 6);
    RegConst(hVM, "OBS_MODE_ROAMING", 7);
    RegConst(hVM, "OBS_MODE_MENU", 8);
    RegConst(hVM, "DAMAGE_NO", 0);
    RegConst(hVM, "DAMAGE_EVENTS_ONLY", 1);
    RegConst(hVM, "DAMAGE_YES", 2);
    RegConst(hVM, "EASING_LINEAR", 0);
    RegConst(hVM, "EASING_SINE_IN", 1);
    RegConst(hVM, "EASING_SINE_OUT", 2);
    RegConst(hVM, "EASING_SINE_INOUT", 3);
    RegConst(hVM, "EASING_CIRC_IN", 4);
    RegConst(hVM, "EASING_CIRC_OUT", 5);
    RegConst(hVM, "EASING_CIRC_INOUT", 6);
    RegConst(hVM, "EASING_CUBIC_IN", 7);
    RegConst(hVM, "EASING_CUBIC_OUT", 8);
    RegConst(hVM, "EASING_CUBIC_INOUT", 9);
    RegConst(hVM, "EASING_BACK_IN", 10);
    RegConst(hVM, "EASING_BACK_OUT", 11);
    RegConst(hVM, "EASING_BACK_INOUT", 12);
    RegConst(hVM, "USABLE_PRIORITY_LOW", 1);
    RegConst(hVM, "USABLE_PRIORITY_MEDIUM", 2);
    RegConst(hVM, "USABLE_PRIORITY_HIGH", 4);
    RegConst(hVM, "USE_INPUT_DEFAULT", 1);
    RegConst(hVM, "USE_INPUT_LONG", 2);
    RegConst(hVM, "USE_INPUT_ALT", 4);
    RegConst(hVM, "TT_JUMP_PAD", 1);
    RegConst(hVM, "TT_TESLA_TRAP", 2);
    RegConst(hVM, "SPF_BLOCKS_AI_NAVIGATION", 2);
    RegConst(hVM, "SPF_CUSTOM_SCRIPT_1", 16);
    RegConst(hVM, "SPF_CUSTOM_SCRIPT_2", 32);
    RegConst(hVM, "SPF_CUSTOM_SCRIPT_3", 64);
    RegConst(hVM, "SPF_CUSTOM_SCRIPT_4", 128);
    RegConst(hVM, "ACT_RESET", 0);
    RegConst(hVM, "ACT_IDLE_CASUAL", 1);
    RegConst(hVM, "ACT_IDLE", 2);
    RegConst(hVM, "ACT_IDLE_COMBAT", 3);
    RegConst(hVM, "ACT_IDLE_COMBAT_AIM", 4);
    RegConst(hVM, "ACT_IDLE_SCAN", 5);
    RegConst(hVM, "ACT_TRANSITION", 6);
    RegConst(hVM, "ACT_COVER", 7);
    RegConst(hVM, "ACT_COVER_MED", 8);
    RegConst(hVM, "ACT_COVER_LOW", 9);
    RegConst(hVM, "ACT_WALK_CASUAL", 10);
    RegConst(hVM, "ACT_WALK", 11);
    RegConst(hVM, "ACT_WALK_AIM", 12);
    RegConst(hVM, "ACT_WALK_AIM_FORWARD", 13);
    RegConst(hVM, "ACT_WALK_AIM_BACKWARD", 14);
    RegConst(hVM, "ACT_WALK_AIM_LEFT", 15);
    RegConst(hVM, "ACT_WALK_AIM_RIGHT", 16);
    RegConst(hVM, "ACT_WALK_CROUCH", 17);
    RegConst(hVM, "ACT_WALK_CROUCH_AIM", 18);
    RegConst(hVM, "ACT_WALK_STUMBLE", 19);
    RegConst(hVM, "ACT_RUN", 20);
    RegConst(hVM, "ACT_RUN_FORWARD", 21);
    RegConst(hVM, "ACT_RUN_BACKWARD", 22);
    RegConst(hVM, "ACT_RUN_LEFT", 23);
    RegConst(hVM, "ACT_RUN_RIGHT", 24);
    RegConst(hVM, "ACT_RUN_UP", 25);
    RegConst(hVM, "ACT_RUN_DOWN", 26);
    RegConst(hVM, "ACT_RUN_AIM", 27);
    RegConst(hVM, "ACT_RUN_AIM_FORWARD", 28);
    RegConst(hVM, "ACT_RUN_AIM_BACKWARD", 29);
    RegConst(hVM, "ACT_RUN_AIM_LEFT", 30);
    RegConst(hVM, "ACT_RUN_AIM_RIGHT", 31);
    RegConst(hVM, "ACT_RUN_AIM_UP", 32);
    RegConst(hVM, "ACT_RUN_AIM_DOWN", 33);
    RegConst(hVM, "ACT_RUN_CROUCH", 34);
    RegConst(hVM, "ACT_RUN_CROUCH_AIM", 35);
    RegConst(hVM, "ACT_SPRINT_UNARMED", 36);
    RegConst(hVM, "ACT_SPRINT", 37);
    RegConst(hVM, "ACT_SPRINT_FORWARD", 38);
    RegConst(hVM, "ACT_SPRINT_BACKWARD", 39);
    RegConst(hVM, "ACT_SPRINT_LEFT", 40);
    RegConst(hVM, "ACT_SPRINT_RIGHT", 41);
    RegConst(hVM, "ACT_SPRINT_RUNAWAY", 42);
    RegConst(hVM, "ACT_SCRIPT_CUSTOM_MOVE", 43);
    RegConst(hVM, "ACT_SCRIPT_CUSTOM_ATTACK", 44);
    RegConst(hVM, "ACT_SCRIPT_CUSTOM_ATTACK2", 45);
    RegConst(hVM, "ACT_RANGE_ATTACK1", 46);
    RegConst(hVM, "ACT_RANGE_ATTACK1_EVASIVE", 47);
    RegConst(hVM, "ACT_RANGE_ATTACK1_SINGLE", 48);
    RegConst(hVM, "ACT_RANGE_ATTACK1_LOW", 49);
    RegConst(hVM, "ACT_RANGE_ATTACK1_LOW_SINGLE", 50);
    RegConst(hVM, "ACT_RANGE_ATTACK2", 51);
    RegConst(hVM, "ACT_RANGE_ATTACK_TWITCH", 52);
    RegConst(hVM, "ACT_SPECIAL_ATTACK_START", 53);
    RegConst(hVM, "ACT_SPECIAL_ATTACK", 54);
    RegConst(hVM, "ACT_SPECIAL_ATTACK_END", 55);
    RegConst(hVM, "ACT_THROW_GRENADE", 56);
    RegConst(hVM, "ACT_FLY", 57);
    RegConst(hVM, "ACT_FALL", 58);
    RegConst(hVM, "ACT_FALL_RECOVERY", 59);
    RegConst(hVM, "ACT_JUMP", 60);
    RegConst(hVM, "ACT_JUMP_START", 61);
    RegConst(hVM, "ACT_JUMP_FLOAT", 62);
    RegConst(hVM, "ACT_JUMP_LAND", 63);
    RegConst(hVM, "ACT_DOUBLEJUMP", 64);
    RegConst(hVM, "ACT_LAND", 65);
    RegConst(hVM, "ACT_CLIMB_UP", 66);
    RegConst(hVM, "ACT_CLIMB_DOWN", 67);
    RegConst(hVM, "ACT_CLIMB_DISMOUNT", 68);
    RegConst(hVM, "ACT_WALLRUN_LEFT", 69);
    RegConst(hVM, "ACT_WALLRUN_RIGHT", 70);
    RegConst(hVM, "ACT_WALLJUMP_LEFT", 71);
    RegConst(hVM, "ACT_WALLJUMP_RIGHT", 72);
    RegConst(hVM, "ACT_CROUCH", 73);
    RegConst(hVM, "ACT_CROUCHIDLE", 74);
    RegConst(hVM, "ACT_CROUCHIDLE_SCAN", 75);
    RegConst(hVM, "ACT_CROUCHIDLE_AIM", 76);
    RegConst(hVM, "ACT_STAND", 77);
    RegConst(hVM, "ACT_SIGNAL_ADVANCE", 78);
    RegConst(hVM, "ACT_SIGNAL_FORWARD", 79);
    RegConst(hVM, "ACT_SIGNAL_GROUP", 80);
    RegConst(hVM, "ACT_SIGNAL_HALT", 81);
    RegConst(hVM, "ACT_SIGNAL_LEFT", 82);
    RegConst(hVM, "ACT_SIGNAL_RIGHT", 83);
    RegConst(hVM, "ACT_SIGNAL_TAKECOVER", 84);
    RegConst(hVM, "ACT_SIGNAL_ACKNOWLEDGE", 85);
    RegConst(hVM, "ACT_SIGNAL_SALUTE", 86);
    RegConst(hVM, "ACT_SIGNAL_SALUTE_HIGH", 87);
    RegConst(hVM, "ACT_SIGNAL_SALUTE_CROUCH", 88);
    RegConst(hVM, "ACT_SIGNAL_FORWARD_CROUCH", 89);
    RegConst(hVM, "ACT_SIGNAL_TAUNT", 90);
    RegConst(hVM, "ACT_SIGNAL_ENRAGE", 91);
    RegConst(hVM, "ACT_SHOOTING_COVER_IDLE", 92);
    RegConst(hVM, "ACT_SHOOTING_COVER_IDLE_L", 93);
    RegConst(hVM, "ACT_SHOOTING_COVER_IDLE_R", 94);
    RegConst(hVM, "ACT_SHOOTING_COVER_CHECK", 95);
    RegConst(hVM, "ACT_SHOOTING_COVER_CHECK_L", 96);
    RegConst(hVM, "ACT_SHOOTING_COVER_CHECK_R", 97);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_FORWARD", 98);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_FORWARD_L", 99);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_FORWARD_R", 100);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_BACKWARD", 101);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_BACKWARD_L", 102);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_BACKWARD_R", 103);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_SIDELEAN", 104);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_SIDELEAN_L", 105);
    RegConst(hVM, "ACT_SHOOTING_COVER_ADVANCE_SIDELEAN_R", 106);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_SIDELEAN", 107);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_SIDELEAN_L", 108);
    RegConst(hVM, "ACT_SHOOTING_COVER_RETREAT_SIDELEAN_R", 109);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_SIDE_L", 110);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_SIDE_R", 111);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_45_L", 112);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_45_R", 113);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_FRONT_L", 114);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_FRONT_R", 115);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_FRONT_INV_L", 116);
    RegConst(hVM, "ACT_SHOOTING_COVER_ARRIVAL_FRONT_INV_R", 117);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE", 118);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE_L", 119);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE_R", 120);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE_ADVANCE", 121);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE_ADVANCE_L", 122);
    RegConst(hVM, "ACT_SHOOTING_COVER_GRENADE_ADVANCE_R", 123);
    RegConst(hVM, "ACT_DISENGAGE", 124);
    RegConst(hVM, "ACT_COWER", 125);
    RegConst(hVM, "ACT_BRACE", 126);
    RegConst(hVM, "ACT_MELEE_ATTACK1", 127);
    RegConst(hVM, "ACT_MELEE_ATTACK_WAIT", 128);
    RegConst(hVM, "ACT_MELEE_HIGH", 129);
    RegConst(hVM, "ACT_MELEE_CHARGE", 130);
    RegConst(hVM, "ACT_MELEE_CHARGE_HIT", 131);
    RegConst(hVM, "ACT_MELEE_CHARGE_MISS", 132);
    RegConst(hVM, "ACT_MELEE_CHARGE_HIGH", 133);
    RegConst(hVM, "ACT_MELEE_CHARGE_HIGH_HIT", 134);
    RegConst(hVM, "ACT_MELEE_CHARGE_HIGH_MISS", 135);
    RegConst(hVM, "ACT_MELEE_RAM", 136);
    RegConst(hVM, "ACT_MELEE_LEFT", 137);
    RegConst(hVM, "ACT_MELEE_RIGHT", 138);
    RegConst(hVM, "ACT_MELEE_BACK", 139);
    RegConst(hVM, "ACT_MELEE_JUMP_UP", 140);
    RegConst(hVM, "ACT_RELOAD", 141);
    RegConst(hVM, "ACT_RELOAD_LOW", 142);
    RegConst(hVM, "ACT_SWITCH_WEAPON", 143);
    RegConst(hVM, "ACT_ARM", 144);
    RegConst(hVM, "ACT_DISARM", 145);
    RegConst(hVM, "ACT_VICTORY_DANCE", 146);
    RegConst(hVM, "ACT_DIESIMPLE", 147);
    RegConst(hVM, "ACT_DIEBACKWARD", 148);
    RegConst(hVM, "ACT_DIEFORWARD", 149);
    RegConst(hVM, "ACT_DIE_LEFT", 150);
    RegConst(hVM, "ACT_DIE_RIGHT", 151);
    RegConst(hVM, "ACT_DIERAGDOLL", 152);
    RegConst(hVM, "ACT_DIE_HEADSHOT", 153);
    RegConst(hVM, "ACT_DIE_CHESTSHOT", 154);
    RegConst(hVM, "ACT_DIE_GUTSHOT", 155);
    RegConst(hVM, "ACT_DIE_BACKSHOT", 156);
    RegConst(hVM, "ACT_DIE_FRONT_CROUCH", 157);
    RegConst(hVM, "ACT_DIE_BACK_CROUCH", 158);
    RegConst(hVM, "ACT_DIE_RUNNING", 159);
    RegConst(hVM, "ACT_DIE_INSTANT_STANDING", 160);
    RegConst(hVM, "ACT_DIE_INSTANT_RUNNING", 161);
    RegConst(hVM, "ACT_DIE_INSTANT_CROUCH", 162);
    RegConst(hVM, "ACT_DIE_KNOCKBACK_FORWARD", 163);
    RegConst(hVM, "ACT_DIE_KNOCKBACK_LEFT", 164);
    RegConst(hVM, "ACT_DIE_KNOCKBACK_RIGHT", 165);
    RegConst(hVM, "ACT_DIE_KNOCKBACK_BACK", 166);
    RegConst(hVM, "ACT_DIE_GRAPPLE", 167);
    RegConst(hVM, "ACT_DIE_BLEEDOUT", 168);
    RegConst(hVM, "ACT_DIE_DOWNED_KILL", 169);
    RegConst(hVM, "ACT_SMALL_FLINCH", 170);
    RegConst(hVM, "ACT_BIG_FLINCH", 171);
    RegConst(hVM, "ACT_STUNNED", 172);
    RegConst(hVM, "ACT_FLINCH_HEAD", 173);
    RegConst(hVM, "ACT_FLINCH_CHEST", 174);
    RegConst(hVM, "ACT_FLINCH_STOMACH", 175);
    RegConst(hVM, "ACT_FLINCH_LEFTARM", 176);
    RegConst(hVM, "ACT_FLINCH_RIGHTARM", 177);
    RegConst(hVM, "ACT_FLINCH_LEFTLEG", 178);
    RegConst(hVM, "ACT_FLINCH_RIGHTLEG", 179);
    RegConst(hVM, "ACT_FLINCH_CROUCH_FRONT", 180);
    RegConst(hVM, "ACT_FLINCH_CROUCH_BACK", 181);
    RegConst(hVM, "ACT_FLINCH_CROUCH_LEFT", 182);
    RegConst(hVM, "ACT_FLINCH_CROUCH_RIGHT", 183);
    RegConst(hVM, "ACT_FLINCH_RUNNING", 184);
    RegConst(hVM, "ACT_FLINCH_RUNNING_BUMP", 185);
    RegConst(hVM, "ACT_FLINCH_RAM_CRASH", 186);
    RegConst(hVM, "ACT_FLINCH_GRAPPLE", 187);
    RegConst(hVM, "ACT_FLINCH_KNOCKBACK_FORWARD", 188);
    RegConst(hVM, "ACT_FLINCH_KNOCKBACK_LEFT", 189);
    RegConst(hVM, "ACT_FLINCH_KNOCKBACK_RIGHT", 190);
    RegConst(hVM, "ACT_FLINCH_KNOCKBACK_BACK", 191);
    RegConst(hVM, "ACT_45_LEFT", 192);
    RegConst(hVM, "ACT_45_RIGHT", 193);
    RegConst(hVM, "ACT_90_LEFT", 194);
    RegConst(hVM, "ACT_90_RIGHT", 195);
    RegConst(hVM, "ACT_180_LEFT", 196);
    RegConst(hVM, "ACT_180_RIGHT", 197);
    RegConst(hVM, "ACT_45_LEFT_CROUCH", 198);
    RegConst(hVM, "ACT_45_RIGHT_CROUCH", 199);
    RegConst(hVM, "ACT_90_LEFT_CROUCH", 200);
    RegConst(hVM, "ACT_90_RIGHT_CROUCH", 201);
    RegConst(hVM, "ACT_180_LEFT_CROUCH", 202);
    RegConst(hVM, "ACT_180_RIGHT_CROUCH", 203);
    RegConst(hVM, "ACT_45_LEFT_NONCOMBAT", 204);
    RegConst(hVM, "ACT_45_RIGHT_NONCOMBAT", 205);
    RegConst(hVM, "ACT_90_LEFT_NONCOMBAT", 206);
    RegConst(hVM, "ACT_90_RIGHT_NONCOMBAT", 207);
    RegConst(hVM, "ACT_180_LEFT_NONCOMBAT", 208);
    RegConst(hVM, "ACT_180_RIGHT_NONCOMBAT", 209);
    RegConst(hVM, "ACT_GESTURE_RANGE_ATTACK1", 210);
    RegConst(hVM, "ACT_GESTURE_GUN_UP", 211);
    RegConst(hVM, "ACT_GESTURE_THREAT_DISPLAY", 212);
    RegConst(hVM, "ACT_GESTURE_BLOCK", 213);
    RegConst(hVM, "ACT_GESTURE_MELEE_ATTACK1", 214);
    RegConst(hVM, "ACT_GESTURE_MELEE_ATTACK2", 215);
    RegConst(hVM, "ACT_GESTURE_MELEE_ATTACK3", 216);
    RegConst(hVM, "ACT_GESTURE_SMALL_FLINCH", 217);
    RegConst(hVM, "ACT_GESTURE_BIG_FLINCH", 218);
    RegConst(hVM, "ACT_GESTURE_FLINCH_BLAST", 219);
    RegConst(hVM, "ACT_GESTURE_FLINCH_BLAST_SHOTGUN", 220);
    RegConst(hVM, "ACT_GESTURE_FLINCH_BLAST_DAMAGED", 221);
    RegConst(hVM, "ACT_GESTURE_FLINCH_BLAST_DAMAGED_SHOTGUN", 222);
    RegConst(hVM, "ACT_GESTURE_FLINCH_HEAD", 223);
    RegConst(hVM, "ACT_GESTURE_FLINCH_CHEST", 224);
    RegConst(hVM, "ACT_GESTURE_FLINCH_STOMACH", 225);
    RegConst(hVM, "ACT_GESTURE_FLINCH_LEFTARM", 226);
    RegConst(hVM, "ACT_GESTURE_FLINCH_RIGHTARM", 227);
    RegConst(hVM, "ACT_GESTURE_FLINCH_LEFTLEG", 228);
    RegConst(hVM, "ACT_GESTURE_FLINCH_RIGHTLEG", 229);
    RegConst(hVM, "ACT_GESTURE_TURN_LEFT", 230);
    RegConst(hVM, "ACT_GESTURE_TURN_RIGHT", 231);
    RegConst(hVM, "ACT_GESTURE_TURN_LEFT45", 232);
    RegConst(hVM, "ACT_GESTURE_TURN_RIGHT45", 233);
    RegConst(hVM, "ACT_GESTURE_TURN_LEFT90", 234);
    RegConst(hVM, "ACT_GESTURE_TURN_RIGHT90", 235);
    RegConst(hVM, "ACT_GESTURE_TURN_LEFT45_FLAT", 236);
    RegConst(hVM, "ACT_GESTURE_TURN_RIGHT45_FLAT", 237);
    RegConst(hVM, "ACT_GESTURE_TURN_LEFT90_FLAT", 238);
    RegConst(hVM, "ACT_GESTURE_TURN_RIGHT90_FLAT", 239);
    RegConst(hVM, "ACT_RANGE_ATTACK_SMG1", 240);
    RegConst(hVM, "ACT_GESTURE_RELOAD", 241);
    RegConst(hVM, "ACT_DODGE_FORWARD", 242);
    RegConst(hVM, "ACT_DODGE_BACKWARD", 243);
    RegConst(hVM, "ACT_DODGE_LEFT", 244);
    RegConst(hVM, "ACT_DODGE_RIGHT", 245);
    RegConst(hVM, "ACT_DODGE_LEFT_FAR", 246);
    RegConst(hVM, "ACT_DODGE_RIGHT_FAR", 247);
    RegConst(hVM, "ACT_DODGE_LEFT_RUN", 248);
    RegConst(hVM, "ACT_DODGE_RIGHT_RUN", 249);
    RegConst(hVM, "ACT_DODGE_LEFT_WALLHOP", 250);
    RegConst(hVM, "ACT_DODGE_RIGHT_WALLHOP", 251);
    RegConst(hVM, "ACT_OPEN_DOOR", 252);
    RegConst(hVM, "ACT_IDLE_CARRY", 253);
    RegConst(hVM, "ACT_WALK_CARRY", 254);
    RegConst(hVM, "ACT_DEPLOY", 255);
    RegConst(hVM, "ACT_DEPLOY_IDLE", 256);
    RegConst(hVM, "ACT_UNDEPLOY", 257);
    RegConst(hVM, "ACT_REACT_JUMPED_OVER", 258);
    RegConst(hVM, "ACT_REACT_SURPRISED", 259);
    RegConst(hVM, "ACT_REACT_SURPRISED_LEFT", 260);
    RegConst(hVM, "ACT_REACT_SURPRISED_RIGHT", 261);
    RegConst(hVM, "ACT_REACT_SURPRISED_BACK", 262);
    RegConst(hVM, "ACT_REACT_BULLET", 263);
    RegConst(hVM, "ACT_REACT_BULLET_FAR", 264);
    RegConst(hVM, "ACT_REACT_CLOAK_APPEAR_NEAR", 265);
    RegConst(hVM, "ACT_REACT_CLOAK_APPEAR_FAR", 266);
    RegConst(hVM, "ACT_REACT_CLOAK_DISAPPEAR_NEAR", 267);
    RegConst(hVM, "ACT_REACT_CLOAK_DISAPPEAR_FAR", 268);
    RegConst(hVM, "ACT_SEARCH_AREA_CLEAR", 269);
    RegConst(hVM, "ACT_SEARCH_LOOK_AROUND", 270);
    RegConst(hVM, "ACT_SEARCH_CORPSE", 271);
    RegConst(hVM, "ACT_SEARCH_WALK", 272);
    RegConst(hVM, "ACT_SEARCH_LEAD_WALK", 273);
    RegConst(hVM, "ACT_RUN_CHECK_LEFT", 274);
    RegConst(hVM, "ACT_RUN_CHECK_RIGHT", 275);
    RegConst(hVM, "ACT_RUN_PEEK_CORNER_LEFT", 276);
    RegConst(hVM, "ACT_RUN_PEEK_CORNER_RIGHT", 277);
    RegConst(hVM, "ACT_PIE_OFF_LEFT", 278);
    RegConst(hVM, "ACT_PIE_OFF_RIGHT", 279);
    RegConst(hVM, "ACT_PIE_OFF_AND_BACK_LEFT", 280);
    RegConst(hVM, "ACT_PIE_OFF_AND_BACK_RIGHT", 281);
    RegConst(hVM, "ACT_RELOAD_DODGE_LEFT", 282);
    RegConst(hVM, "ACT_RELOAD_DODGE_RIGHT", 283);
    RegConst(hVM, "ACT_STAND_TO_CRAWL", 284);
    RegConst(hVM, "ACT_STAND_TO_STAGGER", 285);
    RegConst(hVM, "ACT_STAND_TO_RUN_180_RIGHT", 286);
    RegConst(hVM, "ACT_STAND_TO_RUN_135_RIGHT", 287);
    RegConst(hVM, "ACT_STAND_TO_RUN_90_RIGHT", 288);
    RegConst(hVM, "ACT_STAND_TO_RUN_45_RIGHT", 289);
    RegConst(hVM, "ACT_STAND_TO_RUN_FORWARD", 290);
    RegConst(hVM, "ACT_STAND_TO_RUN_45_LEFT", 291);
    RegConst(hVM, "ACT_STAND_TO_RUN_90_LEFT", 292);
    RegConst(hVM, "ACT_STAND_TO_RUN_135_LEFT", 293);
    RegConst(hVM, "ACT_STAND_TO_RUN_180_LEFT", 294);
    RegConst(hVM, "ACT_STAND_TO_WALK_180_RIGHT", 295);
    RegConst(hVM, "ACT_STAND_TO_WALK_135_RIGHT", 296);
    RegConst(hVM, "ACT_STAND_TO_WALK_90_RIGHT", 297);
    RegConst(hVM, "ACT_STAND_TO_WALK_45_RIGHT", 298);
    RegConst(hVM, "ACT_STAND_TO_WALK_FORWARD", 299);
    RegConst(hVM, "ACT_STAND_TO_WALK_45_LEFT", 300);
    RegConst(hVM, "ACT_STAND_TO_WALK_90_LEFT", 301);
    RegConst(hVM, "ACT_STAND_TO_WALK_135_LEFT", 302);
    RegConst(hVM, "ACT_STAND_TO_WALK_180_LEFT", 303);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_180_RIGHT", 304);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_135_RIGHT", 305);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_90_RIGHT", 306);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_45_RIGHT", 307);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_FORWARD", 308);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_45_LEFT", 309);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_90_LEFT", 310);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_135_LEFT", 311);
    RegConst(hVM, "ACT_STAND_TO_WALK_CASUAL_180_LEFT", 312);
    RegConst(hVM, "ACT_STAND_TO_STRAFE_RIGHT", 313);
    RegConst(hVM, "ACT_STAND_TO_STRAFE_LEFT", 314);
    RegConst(hVM, "ACT_STAND_TO_BACKPEDAL", 315);
    RegConst(hVM, "ACT_CROUCH_TO_STRAFE_RIGHT", 316);
    RegConst(hVM, "ACT_CROUCH_TO_STRAFE_LEFT", 317);
    RegConst(hVM, "ACT_CROUCH_TO_BACKPEDAL", 318);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_180_RIGHT", 319);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_135_RIGHT", 320);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_90_RIGHT", 321);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_45_RIGHT", 322);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_FORWARD", 323);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_45_LEFT", 324);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_90_LEFT", 325);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_135_LEFT", 326);
    RegConst(hVM, "ACT_CROUCH_TO_RUN_180_LEFT", 327);
    RegConst(hVM, "ACT_RUN_TO_STAND_180_RIGHT", 328);
    RegConst(hVM, "ACT_RUN_TO_STAND_135_RIGHT", 329);
    RegConst(hVM, "ACT_RUN_TO_STAND_90_RIGHT", 330);
    RegConst(hVM, "ACT_RUN_TO_STAND_45_RIGHT", 331);
    RegConst(hVM, "ACT_RUN_TO_STAND_FORWARD", 332);
    RegConst(hVM, "ACT_RUN_TO_STAND_45_LEFT", 333);
    RegConst(hVM, "ACT_RUN_TO_STAND_90_LEFT", 334);
    RegConst(hVM, "ACT_RUN_TO_STAND_135_LEFT", 335);
    RegConst(hVM, "ACT_RUN_TO_STAND_180_LEFT", 336);
    RegConst(hVM, "ACT_WALK_TO_STAND_180_RIGHT", 337);
    RegConst(hVM, "ACT_WALK_TO_STAND_135_RIGHT", 338);
    RegConst(hVM, "ACT_WALK_TO_STAND_90_RIGHT", 339);
    RegConst(hVM, "ACT_WALK_TO_STAND_45_RIGHT", 340);
    RegConst(hVM, "ACT_WALK_TO_STAND_FORWARD", 341);
    RegConst(hVM, "ACT_WALK_TO_STAND_45_LEFT", 342);
    RegConst(hVM, "ACT_WALK_TO_STAND_90_LEFT", 343);
    RegConst(hVM, "ACT_WALK_TO_STAND_135_LEFT", 344);
    RegConst(hVM, "ACT_WALK_TO_STAND_180_LEFT", 345);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_180_RIGHT", 346);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_135_RIGHT", 347);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_90_RIGHT", 348);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_45_RIGHT", 349);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_FORWARD", 350);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_45_LEFT", 351);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_90_LEFT", 352);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_135_LEFT", 353);
    RegConst(hVM, "ACT_WALK_CASUAL_TO_STAND_180_LEFT", 354);
    RegConst(hVM, "ACT_STRAFE_TO_STAND_RIGHT", 355);
    RegConst(hVM, "ACT_STRAFE_TO_STAND_LEFT", 356);
    RegConst(hVM, "ACT_STRAFE_TO_STAND_BACKPEDAL", 357);
    RegConst(hVM, "ACT_STRAFE_TO_CROUCH_RIGHT", 358);
    RegConst(hVM, "ACT_STRAFE_TO_CROUCH_LEFT", 359);
    RegConst(hVM, "ACT_STRAFE_TO_CROUCH_BACKPEDAL", 360);
    RegConst(hVM, "ACT_STAND_TO_RUN_BLINDFIRE_180", 361);
    RegConst(hVM, "ACT_EXIT_BACKPEDAL_TO_FORWARD_180", 362);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_180_RIGHT", 363);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_135_RIGHT", 364);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_90_RIGHT", 365);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_45_RIGHT", 366);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_FORWARD", 367);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_45_LEFT", 368);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_90_LEFT", 369);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_135_LEFT", 370);
    RegConst(hVM, "ACT_RUN_TO_CROUCH_180_LEFT", 371);
    RegConst(hVM, "ACT_STAND_TO_FLEE_180_RIGHT", 372);
    RegConst(hVM, "ACT_STAND_TO_FLEE_135_RIGHT", 373);
    RegConst(hVM, "ACT_STAND_TO_FLEE_90_RIGHT", 374);
    RegConst(hVM, "ACT_STAND_TO_FLEE_45_RIGHT", 375);
    RegConst(hVM, "ACT_STAND_TO_FLEE_FORWARD", 376);
    RegConst(hVM, "ACT_STAND_TO_FLEE_45_LEFT", 377);
    RegConst(hVM, "ACT_STAND_TO_FLEE_90_LEFT", 378);
    RegConst(hVM, "ACT_STAND_TO_FLEE_135_LEFT", 379);
    RegConst(hVM, "ACT_STAND_TO_FLEE_180_LEFT", 380);
    RegConst(hVM, "ACT_RUN_TURN_180_RIGHT", 381);
    RegConst(hVM, "ACT_RUN_TURN_135_RIGHT", 382);
    RegConst(hVM, "ACT_RUN_TURN_90_RIGHT", 383);
    RegConst(hVM, "ACT_RUN_TURN_45_RIGHT", 384);
    RegConst(hVM, "ACT_RUN_TURN_FORWARD", 385);
    RegConst(hVM, "ACT_RUN_TURN_45_LEFT", 386);
    RegConst(hVM, "ACT_RUN_TURN_90_LEFT", 387);
    RegConst(hVM, "ACT_RUN_TURN_135_LEFT", 388);
    RegConst(hVM, "ACT_RUN_TURN_180_LEFT", 389);
    RegConst(hVM, "ACT_WALK_TURN_180_RIGHT", 390);
    RegConst(hVM, "ACT_WALK_TURN_135_RIGHT", 391);
    RegConst(hVM, "ACT_WALK_TURN_90_RIGHT", 392);
    RegConst(hVM, "ACT_WALK_TURN_45_RIGHT", 393);
    RegConst(hVM, "ACT_WALK_TURN_FORWARD", 394);
    RegConst(hVM, "ACT_WALK_TURN_45_LEFT", 395);
    RegConst(hVM, "ACT_WALK_TURN_90_LEFT", 396);
    RegConst(hVM, "ACT_WALK_TURN_135_LEFT", 397);
    RegConst(hVM, "ACT_WALK_TURN_180_LEFT", 398);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_180_RIGHT", 399);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_135_RIGHT", 400);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_90_RIGHT", 401);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_45_RIGHT", 402);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_FORWARD", 403);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_45_LEFT", 404);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_90_LEFT", 405);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_135_LEFT", 406);
    RegConst(hVM, "ACT_WALK_CASUAL_TURN_180_LEFT", 407);
    RegConst(hVM, "ACT_KNOCK_AWAY_PHYS_ENTS", 408);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_40", 409);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_64", 410);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_128", 411);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_256", 412);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_640", 413);
    RegConst(hVM, "ACT_TRAVERSE_UP_40", 414);
    RegConst(hVM, "ACT_TRAVERSE_UP_64", 415);
    RegConst(hVM, "ACT_TRAVERSE_UP_128", 416);
    RegConst(hVM, "ACT_TRAVERSE_UP_256", 417);
    RegConst(hVM, "ACT_TRAVERSE_UP_256_CLIMB", 418);
    RegConst(hVM, "ACT_TRAVERSE_UP_640", 419);
    RegConst(hVM, "ACT_TRAVERSE_UP_640_CLIMB", 420);
    RegConst(hVM, "ACT_TRAVERSE_OVER", 421);
    RegConst(hVM, "ACT_TRAVERSE_DOOR", 422);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_128", 423);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_128_REVERSE", 424);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_256", 425);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_256_REVERSE", 426);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_256_DOWN_128", 427);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_256_UP_128", 428);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_512", 429);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_512_REVERSE", 430);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_512_DOWN_128", 431);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_512_UP_128", 432);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_1024", 433);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_1024_REVERSE", 434);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_1024_DOWN_256", 435);
    RegConst(hVM, "ACT_TRAVERSE_ACROSS_1024_UP_256", 436);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_WINDOW_192", 437);
    RegConst(hVM, "ACT_TRAVERSE_UP_WINDOW_192", 438);
    RegConst(hVM, "ACT_TRAVERSE_DOWN_WINDOW_256", 439);
    RegConst(hVM, "ACT_TRAVERSE_UP_WINDOW_256", 440);
    RegConst(hVM, "ACT_DO_NOT_DISTURB", 441);
    RegConst(hVM, "ACT_SPECIFIC_SEQUENCE", 442);
    RegConst(hVM, "ACT_RODEOED_STAND_IDLE", 443);
    RegConst(hVM, "ACT_RODEOED_CROUCH_IDLE", 444);
    RegConst(hVM, "ACT_RODEOED_WALK", 445);
    RegConst(hVM, "ACT_RODEOED_CROUCHWALK", 446);
    RegConst(hVM, "ACT_ZIPLINE_MOUNT", 447);
    RegConst(hVM, "ACT_ZIPLINING", 448);
    RegConst(hVM, "ACT_VM_DRAW", 449);
    RegConst(hVM, "ACT_VM_DRAW_TO_SPRINT", 450);
    RegConst(hVM, "ACT_VM_DRAWFIRST", 451);
    RegConst(hVM, "ACT_VM_DRAWCATCH", 452);
    RegConst(hVM, "ACT_VM_HOLSTER", 453);
    RegConst(hVM, "ACT_VM_HOLSTER_FROM_SPRINT", 454);
    RegConst(hVM, "ACT_VM_RAISE", 455);
    RegConst(hVM, "ACT_VM_RAISE_FROM_SPRINT", 456);
    RegConst(hVM, "ACT_VM_RAISE_FROM_MELEE", 457);
    RegConst(hVM, "ACT_VM_LOWER", 458);
    RegConst(hVM, "ACT_VM_DISCARD", 459);
    RegConst(hVM, "ACT_VM_ADS_IN", 460);
    RegConst(hVM, "ACT_VM_ADS_IN_ALT1", 461);
    RegConst(hVM, "ACT_VM_ADS_IN_ALT2", 462);
    RegConst(hVM, "ACT_VM_ADS_IN_ALT3", 463);
    RegConst(hVM, "ACT_VM_ADS_OUT", 464);
    RegConst(hVM, "ACT_VM_ADS_OUT_ALT1", 465);
    RegConst(hVM, "ACT_VM_ADS_OUT_ALT2", 466);
    RegConst(hVM, "ACT_VM_ADS_OUT_ALT3", 467);
    RegConst(hVM, "ACT_VM_IDLE", 468);
    RegConst(hVM, "ACT_VM_IDLE_ALT1", 469);
    RegConst(hVM, "ACT_VM_IDLE_ALT2", 470);
    RegConst(hVM, "ACT_VM_IDLE_ALT3", 471);
    RegConst(hVM, "ACT_VM_CHARGE", 472);
    RegConst(hVM, "ACT_VM_CHARGE_VER1", 473);
    RegConst(hVM, "ACT_VM_CHARGE_VER2", 474);
    RegConst(hVM, "ACT_VM_CHARGE_VER3", 475);
    RegConst(hVM, "ACT_VM_CHARGE_VER4", 476);
    RegConst(hVM, "ACT_VM_CHARGE_LEVEL_INCREASE", 477);
    RegConst(hVM, "ACT_VM_SPRINT", 478);
    RegConst(hVM, "ACT_VM_FIDGET", 479);
    RegConst(hVM, "ACT_VM_PULLBACK", 480);
    RegConst(hVM, "ACT_VM_PULLBACK_HIGH", 481);
    RegConst(hVM, "ACT_VM_PULLBACK_LOW", 482);
    RegConst(hVM, "ACT_VM_THROW", 483);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK", 484);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT1", 485);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT2", 486);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT3", 487);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_SEQUENTIAL", 488);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT1_SEQUENTIAL", 489);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT2_SEQUENTIAL", 490);
    RegConst(hVM, "ACT_VM_PRIMARYATTACK_ALT3_SEQUENTIAL", 491);
    RegConst(hVM, "ACT_VM_SECONDARYATTACK", 492);
    RegConst(hVM, "ACT_VM_MELEE_ATTACK1", 493);
    RegConst(hVM, "ACT_VM_MELEE_ATTACK2", 494);
    RegConst(hVM, "ACT_VM_MELEE_ATTACK3", 495);
    RegConst(hVM, "ACT_VM_MELEE_KNIFE_FIRST", 496);
    RegConst(hVM, "ACT_VM_MELEE_KNIFE", 497);
    RegConst(hVM, "ACT_VM_MELEE_CHARGE", 498);
    RegConst(hVM, "ACT_VM_RELOAD", 499);
    RegConst(hVM, "ACT_VM_RELOAD_LATE1", 500);
    RegConst(hVM, "ACT_VM_RELOAD_LATE2", 501);
    RegConst(hVM, "ACT_VM_RELOAD_LATE3", 502);
    RegConst(hVM, "ACT_VM_RELOAD_LATE4", 503);
    RegConst(hVM, "ACT_VM_RELOAD_LATE5", 504);
    RegConst(hVM, "ACT_VM_RELOADEMPTY", 505);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE1", 506);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE2", 507);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE3", 508);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE4", 509);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE5", 510);
    RegConst(hVM, "ACT_VM_RELOAD_ALT1", 511);
    RegConst(hVM, "ACT_VM_RELOAD_LATE1_ALT1", 512);
    RegConst(hVM, "ACT_VM_RELOAD_LATE2_ALT1", 513);
    RegConst(hVM, "ACT_VM_RELOAD_LATE3_ALT1", 514);
    RegConst(hVM, "ACT_VM_RELOAD_LATE4_ALT1", 515);
    RegConst(hVM, "ACT_VM_RELOAD_LATE5_ALT1", 516);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_ALT1", 517);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE1_ALT1", 518);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE2_ALT1", 519);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE3_ALT1", 520);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE4_ALT1", 521);
    RegConst(hVM, "ACT_VM_RELOADEMPTY_LATE5_ALT1", 522);
    RegConst(hVM, "ACT_VM_SEGMENTEDRELOAD_LOOP", 523);
    RegConst(hVM, "ACT_VM_SEGMENTEDRELOAD_END", 524);
    RegConst(hVM, "ACT_VM_SEGMENTEDEMPTYRELOAD_END", 525);
    RegConst(hVM, "ACT_VM_DRYFIRE", 526);
    RegConst(hVM, "ACT_VM_HITCENTER", 527);
    RegConst(hVM, "ACT_VM_HITCENTER2", 528);
    RegConst(hVM, "ACT_VM_MISSCENTER", 529);
    RegConst(hVM, "ACT_VM_MISSCENTER2", 530);
    RegConst(hVM, "ACT_VM_HAULBACK", 531);
    RegConst(hVM, "ACT_VM_RECOIL1", 532);
    RegConst(hVM, "ACT_VM_RECOIL2", 533);
    RegConst(hVM, "ACT_VM_RECOIL3", 534);
    RegConst(hVM, "ACT_VM_PICKUP", 535);
    RegConst(hVM, "ACT_VM_RELEASE", 536);
    RegConst(hVM, "ACT_VM_RECHAMBER", 537);
    RegConst(hVM, "ACT_VM_RECHAMBER_LATE1", 538);
    RegConst(hVM, "ACT_VM_RECHAMBER_LATE2", 539);
    RegConst(hVM, "ACT_VM_RECHAMBER_LATE3", 540);
    RegConst(hVM, "ACT_VM_ZIPLINE_MOUNT", 541);
    RegConst(hVM, "ACT_VM_TOSS", 542);
    RegConst(hVM, "ACT_VM_TOSS_OVERHEAD", 543);
    RegConst(hVM, "ACT_VM_TOSS_PREP", 544);
    RegConst(hVM, "ACT_VM_TOSS_PREP_PULLOUT", 545);
    RegConst(hVM, "ACT_VM_TOSS_HOLD", 546);
    RegConst(hVM, "ACT_VM_TOSS_HOLD_SPRINTING", 547);
    RegConst(hVM, "ACT_VM_COOLDOWN", 548);
    RegConst(hVM, "ACT_VM_COOLDOWN_OVERHEAT", 549);
    RegConst(hVM, "ACT_VM_COOLDOWN_OVERHEAT_LATE1", 550);
    RegConst(hVM, "ACT_VM_COOLDOWN_OVERHEAT_LATE2", 551);
    RegConst(hVM, "ACT_VM_COOLDOWN_OVERHEAT_LATE3", 552);
    RegConst(hVM, "ACT_VM_DASH", 553);
    RegConst(hVM, "ACT_VM_GRAPPLE_START", 554);
    RegConst(hVM, "ACT_VM_GRAPPLE_IDLE", 555);
    RegConst(hVM, "ACT_VM_GRAPPLE_STOP", 556);
    RegConst(hVM, "ACT_VM_WEAPON_INSPECT", 557);
    RegConst(hVM, "ACT_VM_JUMP", 558);
    RegConst(hVM, "ACT_VM_DOUBLEJUMP", 559);
    RegConst(hVM, "ACT_VM_LAND", 560);
    RegConst(hVM, "ACT_VM_LAND_LOW", 561);
    RegConst(hVM, "ACT_VM_LAND_MEDIUM", 562);
    RegConst(hVM, "ACT_VM_LAND_HIGH", 563);
    RegConst(hVM, "ACT_VM_WEAPON_MOD_ADD", 564);
    RegConst(hVM, "ACT_VM_WEAPON_MOD_REMOVE", 565);
    RegConst(hVM, "ACT_VM_SUSTAINED_DISCHARGE", 566);
    RegConst(hVM, "ACT_VM_TRAVERSAL_WINDOW_LEFT", 567);
    RegConst(hVM, "ACT_VM_TRAVERSAL_WINDOW_RIGHT", 568);
    RegConst(hVM, "ACT_VM_MANTLE_BELOW", 569);
    RegConst(hVM, "ACT_VM_MANTLE_LEVEL", 570);
    RegConst(hVM, "ACT_VM_MANTLE_ABOVE", 571);
    RegConst(hVM, "ACT_VM_MANTLE_HIGH", 572);
    RegConst(hVM, "ACT_VM_MANTLE_CROUCH_BELOW", 573);
    RegConst(hVM, "ACT_VM_MANTLE_CROUCH_LEVEL", 574);
    RegConst(hVM, "ACT_VM_MANTLE_CROUCH_ABOVE", 575);
    RegConst(hVM, "ACT_VM_MANTLE_CROUCH_HIGH", 576);
    RegConst(hVM, "ACT_VM_MANTLE_IDLE", 577);
    RegConst(hVM, "ACT_VM_MANTLE_JUMPOFF", 578);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_IN", 579);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_IN_ALT1", 580);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_IN_ALT2", 581);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_IN_ALT3", 582);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_OUT", 583);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_OUT_ALT1", 584);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_OUT_ALT2", 585);
    RegConst(hVM, "ACT_VM_ONEHANDED_ADS_OUT_ALT3", 586);
    RegConst(hVM, "ACT_VM_ONEHANDED_IDLE", 587);
    RegConst(hVM, "ACT_VM_ONEHANDED_IDLE_ALT1", 588);
    RegConst(hVM, "ACT_VM_ONEHANDED_IDLE_ALT2", 589);
    RegConst(hVM, "ACT_VM_ONEHANDED_IDLE_ALT3", 590);
    RegConst(hVM, "ACT_VM_ONEHANDED_CHARGE", 591);
    RegConst(hVM, "ACT_VM_ONEHANDED_SPRINT", 592);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK", 593);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT1", 594);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT2", 595);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT3", 596);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_SEQUENTIAL", 597);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT1_SEQUENTIAL", 598);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT2_SEQUENTIAL", 599);
    RegConst(hVM, "ACT_VM_ONEHANDED_PRIMARYATTACK_ALT3_SEQUENTIAL", 600);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD", 601);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE1", 602);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE2", 603);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE3", 604);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE4", 605);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE5", 606);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY", 607);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE1", 608);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE2", 609);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE3", 610);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE4", 611);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE5", 612);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_ALT1", 613);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE1_ALT1", 614);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE2_ALT1", 615);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE3_ALT1", 616);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE4_ALT1", 617);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOAD_LATE5_ALT1", 618);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_ALT1", 619);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE1_ALT1", 620);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE2_ALT1", 621);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE3_ALT1", 622);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE4_ALT1", 623);
    RegConst(hVM, "ACT_VM_ONEHANDED_RELOADEMPTY_LATE5_ALT1", 624);
    RegConst(hVM, "ACT_VM_ONEHANDED_SEGMENTEDRELOAD_LOOP", 625);
    RegConst(hVM, "ACT_VM_ONEHANDED_SEGMENTEDRELOAD_END", 626);
    RegConst(hVM, "ACT_VM_ONEHANDED_SEGMENTEDEMPTYRELOAD_END", 627);
    RegConst(hVM, "ACT_VM_ONEHANDED_RECHAMBER", 628);
    RegConst(hVM, "ACT_VM_ONEHANDED_RECHAMBER_LATE1", 629);
    RegConst(hVM, "ACT_VM_ONEHANDED_RECHAMBER_LATE2", 630);
    RegConst(hVM, "ACT_VM_ONEHANDED_RECHAMBER_LATE3", 631);
    RegConst(hVM, "ACT_VM_ONEHANDED_DRAW", 632);
    RegConst(hVM, "ACT_VM_ONEHANDED_DRAWFIRST", 633);
    RegConst(hVM, "ACT_VM_ONEHANDED_HOLSTER", 634);
    RegConst(hVM, "ACT_VM_ONEHANDED_LOWER", 635);
    RegConst(hVM, "ACT_VM_ONEHANDED_RAISE", 636);
    RegConst(hVM, "ACT_VM_ONEHANDED_RAISE_FROM_SPRINT", 637);
    RegConst(hVM, "ACT_VM_ONEHANDED_RAISE_FROM_MELEE", 638);
    RegConst(hVM, "ACT_VM_ONEHANDED_TOSS", 639);
    RegConst(hVM, "ACT_VM_ONEHANDED_TOSS_OVERHEAD", 640);
    RegConst(hVM, "ACT_VM_ONEHANDED_TOSS_PREP", 641);
    RegConst(hVM, "ACT_VM_ONEHANDED_TOSS_PREP_PULLOUT", 642);
    RegConst(hVM, "ACT_VM_ONEHANDED_TOSS_HOLD", 643);
    RegConst(hVM, "ACT_VM_ONEHANDED_COOLDOWN_OVERHEAT", 644);
    RegConst(hVM, "ACT_VM_ONEHANDED_COOLDOWN_OVERHEAT_LATE1", 645);
    RegConst(hVM, "ACT_VM_ONEHANDED_COOLDOWN_OVERHEAT_LATE2", 646);
    RegConst(hVM, "ACT_VM_ONEHANDED_COOLDOWN_OVERHEAT_LATE3", 647);
    RegConst(hVM, "ACT_VM_ONEHANDED_SUSTAINED_DISCHARGE", 648);
    RegConst(hVM, "ACT_MP_STAND_IDLE", 649);
    RegConst(hVM, "ACT_MP_CROUCH_IDLE", 650);
    RegConst(hVM, "ACT_MP_CROUCH_DEPLOYED_IDLE", 651);
    RegConst(hVM, "ACT_MP_CROUCH_DEPLOYED", 652);
    RegConst(hVM, "ACT_MP_DEPLOYED_IDLE", 653);
    RegConst(hVM, "ACT_MP_RUN", 654);
    RegConst(hVM, "ACT_MP_RUN_FORWARD", 655);
    RegConst(hVM, "ACT_MP_RUN_BACKWARD", 656);
    RegConst(hVM, "ACT_MP_RUN_LEFT", 657);
    RegConst(hVM, "ACT_MP_RUN_RIGHT", 658);
    RegConst(hVM, "ACT_MP_STAGGERED_RUN", 659);
    RegConst(hVM, "ACT_MP_STAGGERED_RUN_FORWARD", 660);
    RegConst(hVM, "ACT_MP_STAGGERED_RUN_BACKWARD", 661);
    RegConst(hVM, "ACT_MP_STAGGERED_RUN_LEFT", 662);
    RegConst(hVM, "ACT_MP_STAGGERED_RUN_RIGHT", 663);
    RegConst(hVM, "ACT_MP_WALK", 664);
    RegConst(hVM, "ACT_MP_WALK_FORWARD", 665);
    RegConst(hVM, "ACT_MP_WALK_BACKWARD", 666);
    RegConst(hVM, "ACT_MP_WALK_LEFT", 667);
    RegConst(hVM, "ACT_MP_WALK_RIGHT", 668);
    RegConst(hVM, "ACT_MP_STAGGERED_WALK", 669);
    RegConst(hVM, "ACT_MP_STAGGERED_WALK_FORWARD", 670);
    RegConst(hVM, "ACT_MP_STAGGERED_WALK_BACKWARD", 671);
    RegConst(hVM, "ACT_MP_STAGGERED_WALK_LEFT", 672);
    RegConst(hVM, "ACT_MP_STAGGERED_WALK_RIGHT", 673);
    RegConst(hVM, "ACT_MP_AIRWALK", 674);
    RegConst(hVM, "ACT_MP_CROUCHWALK", 675);
    RegConst(hVM, "ACT_MP_CROUCHWALK_FORWARD", 676);
    RegConst(hVM, "ACT_MP_CROUCHWALK_BACKWARD", 677);
    RegConst(hVM, "ACT_MP_CROUCHWALK_LEFT", 678);
    RegConst(hVM, "ACT_MP_CROUCHWALK_RIGHT", 679);
    RegConst(hVM, "ACT_MP_STAGGERED_CROUCHWALK", 680);
    RegConst(hVM, "ACT_MP_STAGGERED_CROUCHWALK_FORWARD", 681);
    RegConst(hVM, "ACT_MP_STAGGERED_CROUCHWALK_BACKWARD", 682);
    RegConst(hVM, "ACT_MP_STAGGERED_CROUCHWALK_LEFT", 683);
    RegConst(hVM, "ACT_MP_STAGGERED_CROUCHWALK_RIGHT", 684);
    RegConst(hVM, "ACT_MP_SPRINT", 685);
    RegConst(hVM, "ACT_MP_STAGGERED_SPRINT", 686);
    RegConst(hVM, "ACT_MP_SLIDE", 687);
    RegConst(hVM, "ACT_MP_SLIDE_FORWARD", 688);
    RegConst(hVM, "ACT_MP_SLIDE_BACKWARD", 689);
    RegConst(hVM, "ACT_MP_SLIDE_LEFT", 690);
    RegConst(hVM, "ACT_MP_SLIDE_RIGHT", 691);
    RegConst(hVM, "ACT_MP_JUMP", 692);
    RegConst(hVM, "ACT_MP_JUMP_START", 693);
    RegConst(hVM, "ACT_MP_JUMP_FLOAT", 694);
    RegConst(hVM, "ACT_MP_JUMP_LAND", 695);
    RegConst(hVM, "ACT_MP_JUMP_LAND_FORWARD", 696);
    RegConst(hVM, "ACT_MP_JUMP_LAND_BACKWARD", 697);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LEFT", 698);
    RegConst(hVM, "ACT_MP_JUMP_LAND_RIGHT", 699);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LOW", 700);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LOW_FORWARD", 701);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LOW_BACKWARD", 702);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LOW_LEFT", 703);
    RegConst(hVM, "ACT_MP_JUMP_LAND_LOW_RIGHT", 704);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MEDIUM", 705);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MEDIUM_FORWARD", 706);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MEDIUM_BACKWARD", 707);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MEDIUM_LEFT", 708);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MEDIUM_RIGHT", 709);
    RegConst(hVM, "ACT_MP_JUMP_LAND_HIGH", 710);
    RegConst(hVM, "ACT_MP_JUMP_LAND_HIGH_FORWARD", 711);
    RegConst(hVM, "ACT_MP_JUMP_LAND_HIGH_BACKWARD", 712);
    RegConst(hVM, "ACT_MP_JUMP_LAND_HIGH_LEFT", 713);
    RegConst(hVM, "ACT_MP_JUMP_LAND_HIGH_RIGHT", 714);
    RegConst(hVM, "ACT_MP_JUMP_IMPACT_N", 715);
    RegConst(hVM, "ACT_MP_JUMP_IMPACT_E", 716);
    RegConst(hVM, "ACT_MP_JUMP_IMPACT_W", 717);
    RegConst(hVM, "ACT_MP_JUMP_IMPACT_S", 718);
    RegConst(hVM, "ACT_MP_JUMP_IMPACT_TOP", 719);
    RegConst(hVM, "ACT_MP_DOUBLEJUMP", 720);
    RegConst(hVM, "ACT_MP_DEPLOYED", 721);
    RegConst(hVM, "ACT_MP_VCD", 722);
    RegConst(hVM, "ACT_MP_DODGE", 723);
    RegConst(hVM, "ACT_MP_DODGE_FORWARD", 724);
    RegConst(hVM, "ACT_MP_DODGE_BACKWARD", 725);
    RegConst(hVM, "ACT_MP_DODGE_LEFT", 726);
    RegConst(hVM, "ACT_MP_DODGE_RIGHT", 727);
    RegConst(hVM, "ACT_MP_DODGE_FLOAT", 728);
    RegConst(hVM, "ACT_MP_DODGE_FLOAT_FORWARD", 729);
    RegConst(hVM, "ACT_MP_DODGE_FLOAT_BACKWARD", 730);
    RegConst(hVM, "ACT_MP_DODGE_FLOAT_LEFT", 731);
    RegConst(hVM, "ACT_MP_DODGE_FLOAT_RIGHT", 732);
    RegConst(hVM, "ACT_MP_DODGE_LAND", 733);
    RegConst(hVM, "ACT_MP_DODGE_LAND_FORWARD", 734);
    RegConst(hVM, "ACT_MP_DODGE_LAND_BACKWARD", 735);
    RegConst(hVM, "ACT_MP_DODGE_LAND_LEFT", 736);
    RegConst(hVM, "ACT_MP_DODGE_LAND_RIGHT", 737);
    RegConst(hVM, "ACT_MP_WALLRUN_UP", 738);
    RegConst(hVM, "ACT_MP_WALLRUN_LEFT", 739);
    RegConst(hVM, "ACT_MP_WALLRUN_RIGHT", 740);
    RegConst(hVM, "ACT_MP_WALLRUN_FALL_BACK", 741);
    RegConst(hVM, "ACT_MP_WALLRUN_FALL_FRONT", 742);
    RegConst(hVM, "ACT_MP_WALLRUN_FALL_LEFT", 743);
    RegConst(hVM, "ACT_MP_WALLRUN_FALL_RIGHT", 744);
    RegConst(hVM, "ACT_MP_WALLHANG_IDLE", 745);
    RegConst(hVM, "ACT_MP_WALLHANG_LEFT", 746);
    RegConst(hVM, "ACT_MP_WALLHANG_RIGHT", 747);
    RegConst(hVM, "ACT_MP_WALLHANG_UP", 748);
    RegConst(hVM, "ACT_MP_WALLHANG_FRONT", 749);
    RegConst(hVM, "ACT_MP_WALLJUMP_LEFT", 750);
    RegConst(hVM, "ACT_MP_WALLJUMP_RIGHT", 751);
    RegConst(hVM, "ACT_MP_WALLJUMP_UP", 752);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE", 753);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_END_FORWARD", 754);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_END_BACKWARD_LEFT", 755);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_END_BACKWARD_RIGHT", 756);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_END_LEFT", 757);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_END_RIGHT", 758);
    RegConst(hVM, "ACT_MP_CROUCHSLIDE_AIR", 759);
    RegConst(hVM, "ACT_MP_GRAPPLE", 760);
    RegConst(hVM, "ACT_MP_GESTURE_GRAPPLE_FIRE", 761);
    RegConst(hVM, "ACT_MP_FREEFALL", 762);
    RegConst(hVM, "ACT_MP_FREEFALL_ANTICIPATE", 763);
    RegConst(hVM, "ACT_MP_FREEFALL_TRANSITION_TO_ANTICIPATE", 764);
    RegConst(hVM, "ACT_MP_FREEFALL_TRANSITION_FROM_ANTICIPATE", 765);
    RegConst(hVM, "ACT_MP_VEHICLE_DRIVER_IDLE", 766);
    RegConst(hVM, "ACT_MP_TRAVERSAL_WINDOW_LEFT", 767);
    RegConst(hVM, "ACT_MP_TRAVERSAL_WINDOW_RIGHT", 768);
    RegConst(hVM, "ACT_MP_MANTLE_BELOW", 769);
    RegConst(hVM, "ACT_MP_MANTLE_LEVEL", 770);
    RegConst(hVM, "ACT_MP_MANTLE_ABOVE", 771);
    RegConst(hVM, "ACT_MP_MANTLE_HIGH", 772);
    RegConst(hVM, "ACT_MP_MANTLE_CROUCH_BELOW", 773);
    RegConst(hVM, "ACT_MP_MANTLE_CROUCH_LEVEL", 774);
    RegConst(hVM, "ACT_MP_MANTLE_CROUCH_ABOVE", 775);
    RegConst(hVM, "ACT_MP_MANTLE_CROUCH_HIGH", 776);
    RegConst(hVM, "ACT_MP_MANTLE_IDLE", 777);
    RegConst(hVM, "ACT_MP_MANTLE_JUMPOFF", 778);
    RegConst(hVM, "ACT_MP_ATTACK_STAND_PRIMARYFIRE", 779);
    RegConst(hVM, "ACT_MP_ATTACK_STAND_SECONDARYFIRE", 780);
    RegConst(hVM, "ACT_MP_ATTACK_STAND_GRENADE", 781);
    RegConst(hVM, "ACT_MP_ATTACK_STAND_GRENADE_PULLOUT", 782);
    RegConst(hVM, "ACT_MP_ATTACK_CROUCH_PRIMARYFIRE", 783);
    RegConst(hVM, "ACT_MP_ATTACK_CROUCH_SECONDARYFIRE", 784);
    RegConst(hVM, "ACT_MP_ATTACK_CROUCH_GRENADE", 785);
    RegConst(hVM, "ACT_MP_ATTACK_AIRWALK_PRIMARYFIRE", 786);
    RegConst(hVM, "ACT_MP_ATTACK_AIRWALK_SECONDARYFIRE", 787);
    RegConst(hVM, "ACT_MP_ATTACK_AIRWALK_GRENADE", 788);
    RegConst(hVM, "ACT_MP_RELOAD_STAND", 789);
    RegConst(hVM, "ACT_MP_RELOAD_CROUCH", 790);
    RegConst(hVM, "ACT_MP_OFFHAND_START", 791);
    RegConst(hVM, "ACT_MP_OFFHAND_END", 792);
    RegConst(hVM, "ACT_MP_OFFHAND_FIRE", 793);
    RegConst(hVM, "ACT_MP_OFFHAND_CHARGING", 794);
    RegConst(hVM, "ACT_MP_OFFHAND_CHARGING_ALT_1", 795);
    RegConst(hVM, "ACT_MP_OFFHAND_CHARGING_ALT_2", 796);
    RegConst(hVM, "ACT_MP_OFFHAND_CHARGING_ALT_3", 797);
    RegConst(hVM, "ACT_MP_OFFHAND_CHARGING_ALT_4", 798);
    RegConst(hVM, "ACT_MP_MELEE", 799);
    RegConst(hVM, "ACT_MP_MELEE_KNIFE_FIRST", 800);
    RegConst(hVM, "ACT_MP_MELEE_KNIFE", 801);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_RIFLE_TO_RIFLE", 802);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_RIFLE_TO_PISTOL", 803);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_RIFLE_TO_ROCKET", 804);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_PISTOL_TO_PISTOL", 805);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_PISTOL_TO_RIFLE", 806);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_PISTOL_TO_ROCKET", 807);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_ROCKET_TO_ROCKET", 808);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_ROCKET_TO_RIFLE", 809);
    RegConst(hVM, "ACT_MP_EQUIP_FROM_ROCKET_TO_PISTOL", 810);
    RegConst(hVM, "ACT_MP_LOOT_IDLE_STAND", 811);
    RegConst(hVM, "ACT_MP_LOOT_IDLE_CROUCH", 812);
    RegConst(hVM, "ACT_TRANSITION_TO_DOWNED_FROM_STANDING", 813);
    RegConst(hVM, "ACT_TRANSITION_TO_STANDING_FROM_DOWNED", 814);
    RegConst(hVM, "ACT_MP_DOWNED_IDLE", 815);
    RegConst(hVM, "ACT_MP_DOWNED_CRAWL", 816);
    RegConst(hVM, "ACT_MP_DOWNED_CRAWL_FORWARD", 817);
    RegConst(hVM, "ACT_MP_DOWNED_CRAWL_BACKWARD", 818);
    RegConst(hVM, "ACT_MP_DOWNED_CRAWL_LEFT", 819);
    RegConst(hVM, "ACT_MP_DOWNED_CRAWL_RIGHT", 820);
    RegConst(hVM, "ACT_MP_MENU_LOBBY_LEFT_IDLE", 821);
    RegConst(hVM, "ACT_MP_MENU_LOBBY_CENTER_IDLE", 822);
    RegConst(hVM, "ACT_MP_MENU_LOBBY_RIGHT_IDLE", 823);
    RegConst(hVM, "ACT_MP_MENU_LOBBY_SELECT_IDLE", 824);
    RegConst(hVM, "ACT_MP_MENU_MAIN_INTRO", 825);
    RegConst(hVM, "ACT_MP_MENU_MAIN_IDLE", 826);
    RegConst(hVM, "ACT_MP_MENU_READYUP_INTRO", 827);
    RegConst(hVM, "ACT_MP_MENU_READYUP_IDLE", 828);
    RegConst(hVM, "ACT_MP_MENU_DETAILS_INTRO", 829);
    RegConst(hVM, "ACT_MP_MENU_DETAILS_IDLE", 830);
    RegConst(hVM, "ACT_MP_MENU_SQUAD_IDLE", 831);
    RegConst(hVM, "ACT_MP_MENU_GROUPSHOT_SLOT_A", 832);
    RegConst(hVM, "ACT_MP_MENU_GROUPSHOT_SLOT_B", 833);
    RegConst(hVM, "ACT_MP_MENU_GROUPSHOT_SLOT_C", 834);
    RegConst(hVM, "ACT_MP_MENU_LOOT_CEREMONY_IDLE", 835);
    RegConst(hVM, "ACT_MP_STAND_PRIMARY", 836);
    RegConst(hVM, "ACT_MP_CROUCH_PRIMARY", 837);
    RegConst(hVM, "ACT_MP_RUN_PRIMARY", 838);
    RegConst(hVM, "ACT_MP_WALK_PRIMARY", 839);
    RegConst(hVM, "ACT_MP_AIRWALK_PRIMARY", 840);
    RegConst(hVM, "ACT_MP_CROUCHWALK_PRIMARY", 841);
    RegConst(hVM, "ACT_MP_JUMP_PRIMARY", 842);
    RegConst(hVM, "ACT_MP_JUMP_START_PRIMARY", 843);
    RegConst(hVM, "ACT_MP_JUMP_FLOAT_PRIMARY", 844);
    RegConst(hVM, "ACT_MP_JUMP_LAND_PRIMARY", 845);
    RegConst(hVM, "ACT_MP_DEPLOYED_PRIMARY", 846);
    RegConst(hVM, "ACT_MP_STAND_SECONDARY", 847);
    RegConst(hVM, "ACT_MP_RUN_SECONDARY", 848);
    RegConst(hVM, "ACT_MP_STAND_MELEE", 849);
    RegConst(hVM, "ACT_MP_CROUCH_MELEE", 850);
    RegConst(hVM, "ACT_MP_RUN_MELEE", 851);
    RegConst(hVM, "ACT_MP_WALK_MELEE", 852);
    RegConst(hVM, "ACT_MP_AIRWALK_MELEE", 853);
    RegConst(hVM, "ACT_MP_CROUCHWALK_MELEE", 854);
    RegConst(hVM, "ACT_MP_JUMP_MELEE", 855);
    RegConst(hVM, "ACT_MP_JUMP_START_MELEE", 856);
    RegConst(hVM, "ACT_MP_JUMP_FLOAT_MELEE", 857);
    RegConst(hVM, "ACT_MP_JUMP_LAND_MELEE", 858);
    RegConst(hVM, "ACT_MP_GESTURE_FLINCH_BACKWARDS", 859);
    RegConst(hVM, "ACT_MP_GESTURE_FLINCH_LEFT", 860);
    RegConst(hVM, "ACT_MP_GESTURE_FLINCH_FORWARDS", 861);
    RegConst(hVM, "ACT_MP_GESTURE_FLINCH_RIGHT", 862);
    RegConst(hVM, "ACT_MP_DEATH_CRUSH", 863);
    RegConst(hVM, "ACT_MP_DEATH_GENERIC", 864);
    RegConst(hVM, "ACT_MP_DEATH_CROUCH", 865);
    RegConst(hVM, "ACT_MP_DEATH_WALK", 866);
    RegConst(hVM, "ACT_MP_DEATH_WALK_FORWARD", 867);
    RegConst(hVM, "ACT_MP_DEATH_WALK_BACKWARD", 868);
    RegConst(hVM, "ACT_MP_DEATH_WALK_LEFT", 869);
    RegConst(hVM, "ACT_MP_DEATH_WALK_RIGHT", 870);
    RegConst(hVM, "ACT_MP_DEATH_RUN", 871);
    RegConst(hVM, "ACT_MP_DEATH_RUN_FORWARD", 872);
    RegConst(hVM, "ACT_MP_DEATH_RUN_BACKWARD", 873);
    RegConst(hVM, "ACT_MP_DEATH_RUN_LEFT", 874);
    RegConst(hVM, "ACT_MP_DEATH_RUN_RIGHT", 875);
    RegConst(hVM, "ACT_MP_DEATH_SPRINT", 876);
    RegConst(hVM, "ACT_MP_DEATH_SPRINT_FORWARD", 877);
    RegConst(hVM, "ACT_MP_RUN_SPEEDPAINT_PRIMARY", 878);
    RegConst(hVM, "ACT_MP_DROWNING_PRIMARY", 879);
    RegConst(hVM, "ACT_MP_LONG_FALL_PRIMARY", 880);
    RegConst(hVM, "ACT_MP_TRACTORBEAM_FLOAT_PRIMARY", 881);
    RegConst(hVM, "ACT_MP_DEATH_CRUSH_PRIMARY", 882);
    RegConst(hVM, "HIGHLIGHT_VIS_NONE", 0);
    RegConst(hVM, "HIGHLIGHT_VIS_FORCE_ON", 1);
    RegConst(hVM, "HIGHLIGHT_VIS_ALWAYS", 2);
    RegConst(hVM, "HIGHLIGHT_VIS_LOS", 5);
    RegConst(hVM, "HIGHLIGHT_VIS_LOS_ENTSONLYCONTENTSBLOCK", 6);
    RegConst(hVM, "HIGHLIGHT_VIS_OCCLUDED", 3);
    RegConst(hVM, "HIGHLIGHT_VIS_FULL_VIEW", 4);
    RegConst(hVM, "HIGHLIGHT_FLAG_ADS_FADE", 1);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_NOT_FULL_HEALTH", 2);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_CAN_PICK_UP_CLIP", 4);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_CAN_PICK_UP_OFFHAND", 8);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_WEAKPOINT_VISIBLE", 16);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_PILOT", 32);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_TITAN", 64);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_SAME_TEAM", 128);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_DIFFERENT_TEAM", 256);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_FRIENDLY_TEAM", 512);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_ENEMY_TEAM", 1024);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_LOCAL_PLAYER_IS_OWNER", 2048);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_LOW_MOVEMENT", 4096);
    RegConst(hVM, "HIGHLIGHT_FLAG_REQUIRE_HIGH_MOVEMENT", 8192);
    RegConst(hVM, "HIGHLIGHT_FLAG_CHECK_OFTEN", 16384);
    RegConst(hVM, "HIGHLIGHT_FLAG_DISABLE_DEATH_FADE", 65536);
    RegConst(hVM, "WPF_NONE", 0);
    RegConst(hVM, "WPF_VISBILITY_LOS", 1);
    RegConst(hVM, "WPF_VISIBILITY_SONAR", 2);
    RegConst(hVM, "WPF_DEPLOYABLE", 4);
    RegConst(hVM, "WPF_DYNAMIC_UPDATE", 8);
    RegConst(hVM, "WPF_IS_VISIBLE", 16);
    RegConst(hVM, "WPF_IN_RANGE", 32);
    RegConst(hVM, "KBT_TAPPED", 0);
    RegConst(hVM, "KBT_HELD", 1);
    RegConst(hVM, "CHARGE_ACTIVITY_ANIM_COUNT", 5);
    RegConst(hVM, "HIGHLIGHT_STATE_MAX_VALUE", 63);
    for (int i = 0; i < 14; ++i)
        RegConst(hVM, g_ConstNames_14131B100[i], i);
    for (int i = 0; i < g_ConstVec_160697A30.m_Size; ++i)
        RegConst(hVM, g_ConstVec_160697A30.m_pMemory[i], i);
    sq_pop_1410A2700(hVM);
}
} // namespace ClientScriptConstants

// ===========================================================================
namespace InputEntityConstReg
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" void SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void RegEnumInline(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    PushIntInline(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void RegEnumMixed(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void RegEnumOutline(SQVM* v, const char* name, s32 val)
{
    SQ_PushString_141061A50(v, name, -1);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void SQPopInline(SQVM* v)
{
    u32 idx = v->m_nTop - 1;
    v->m_nTop = idx;
    SQObject& slot = v->m_pStack[idx];
    u32 ot = slot.m_Type;
    slot.m_Type = 0x01000001;
    slot.m_Pad04 = 0;
    SQRefCounted* pOld = slot.m_pRef;
    if (ot & 0x08000000)
    {
        slot.m_pRef = nullptr;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        slot.m_pRef = nullptr;
    }
}

} // namespace InputEntityConstReg

namespace InputEntityConstReg
{

// @decomp va=0x1408bc230 symbol=RegisterInputAndEntityConstants_1408BC230 status=cleaned name=RegisterInputAndEntityConstants subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterInputAndEntityConstants_1408BC230(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);
    RegEnumInline(v, "IN_ATTACK", 1);
    RegEnumInline(v, "IN_JUMP", 2);
    RegEnumInline(v, "IN_DUCK", 4);
    RegEnumInline(v, "IN_FORWARD", 8);
    RegEnumInline(v, "IN_BACK", 0x10);
    RegEnumInline(v, "IN_USE", 0x20);
    RegEnumInline(v, "IN_PAUSEMENU", 0x40);
    RegEnumInline(v, "IN_LEFT", 0x80);
    RegEnumInline(v, "IN_RIGHT", 0x100);
    RegEnumInline(v, "IN_MOVELEFT", 0x200);
    RegEnumInline(v, "IN_MOVERIGHT", 0x400);
    RegEnumInline(v, "IN_WALK", 0x800);
    RegEnumInline(v, "IN_RELOAD", 0x1000);
    RegEnumInline(v, "IN_USE_LONG", 0x2000);
    RegEnumMixed(v, "IN_WEAPON_DISCARD", 0x4000);
    RegEnumOutline(v, "IN_SPEED", 0x8000);
    RegEnumOutline(v, "IN_ZOOM", 0x10000);
    RegEnumOutline(v, "IN_ZOOM_TOGGLE", 0x20000);
    RegEnumOutline(v, "IN_MELEE", 0x40000);
    RegEnumOutline(v, "IN_WEAPON_CYCLE", 0x80000);
    RegEnumOutline(v, "IN_OFFHAND0", 0x100000);
    RegEnumOutline(v, "IN_OFFHAND1", 0x200000);
    RegEnumOutline(v, "IN_OFFHAND2", 0x400000);
    RegEnumOutline(v, "IN_OFFHAND3", 0x800000);
    RegEnumOutline(v, "IN_OFFHAND4", 0x1000000);
    RegEnumOutline(v, "IN_OFFHAND_QUICK", 0x2000000);
    RegEnumOutline(v, "IN_DUCKTOGGLE", 0x4000000);
    RegEnumOutline(v, "IN_USE_AND_RELOAD", 0x8000000);
    RegEnumOutline(v, "IN_DODGE", 0x10000000);
    RegEnumOutline(v, "IN_VARIABLE_SCOPE_TOGGLE", 0x20000000);
    RegEnumOutline(v, "IN_PING", 0x40000000);
    RegEnumOutline(v, "IN_USE_ALT", (s32)0x80000000);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_NONE", 0);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_IDLE", 1);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_CROUCH_IDLE", 2);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_CROUCH_WALK", 9);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_WALLHANG", 3);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_WALLRUN", 11);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_AIRBORNE", 4);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_SLIDING", 10);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_WALK", 6);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_RUN", 7);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_SPRINT", 8);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_STRAFE", 12);
    RegEnumOutline(v, "ACT_MP_CROUCHWALK_RIGHT", 0x2A7);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_DYING", 14);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_COUNT", 15);
    RegEnumOutline(v, "PLAYER_DECOY_STATE_ANIMATION_DRIVEN", 5);
    RegEnumOutline(v, "SOLID_BBOX", 2);
    RegEnumOutline(v, "SOLID_OBB", 3);
    RegEnumOutline(v, "SOLID_VPHYSICS", 6);
    RegEnumOutline(v, "SOLID_HITBOXES", 8);
    RegEnumOutline(v, "SOLID_CYLINDER", 10);
    RegEnumOutline(v, "SOLID_CAPSULE", 11);
    RegEnumOutline(v, "PLAYERPOSE_STANDING", 0);
    RegEnumOutline(v, "PLAYERPOSE_CROUCHING", 1);
    RegEnumOutline(v, "PLAYERPOSE_DEAD", 2);
    RegEnumOutline(v, "PLAYERPOSE_OBSERVING", 3);
    RegEnumOutline(v, "PARTICLE_SCRIPT_FLAG_DISABLE_UPDATE", 4);
    RegEnumOutline(v, "PARTICLE_SCRIPT_FLAG_DISABLE_DRAW", 2);
    RegEnumOutline(v, "PARTICLE_SCRIPT_FLAG_NO_DESATURATE", 8);
    SQ_PopConstTable_1410A2700(v);
}
} // namespace InputEntityConstReg

// ===========================================================================
namespace DamageFlagConstReg
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString_141061A50(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void SQ_PushInteger_141061C70(SQVM* v, s32 nVal);
extern "C" void SQ_NewSlot_141064250(SQVM* v, s32 idx);
extern "C" void SQ_PopConstTable_1410A2700(SQVM* v);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void RegEnumInline(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    PushIntInline(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void RegEnumMixed(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void RegEnumOutline(SQVM* v, const char* name, s32 val)
{
    SQ_PushString_141061A50(v, name, -1);
    SQ_PushInteger_141061C70(v, val);
    SQ_NewSlot_141064250(v, -3);
}

FORCEINLINE void SQPopInline(SQVM* v)
{
    u32 top = v->m_nTop - 1;
    v->m_nTop = top;
    SQObject& o = v->m_pStack[top];
    if (o.m_Type & 0x08000000u)
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        SQRefCounted* p = o.m_pRef;
        o.m_Raw64 = 0;
        if (--p->m_nRefCount == 0)
            p->Release();
    }
    else
    {
        o.m_Type = 0x01000001u;
        o.m_Pad04 = 0;
        o.m_Raw64 = 0;
    }
}

} // namespace DamageFlagConstReg

namespace DamageFlagConstReg
{

// @decomp va=0x1408a2ba0 symbol=RegisterDamageFlagConstants_1408A2BA0 status=cleaned name=RegisterDamageFlagConstants subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterDamageFlagConstants_1408A2BA0(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);
    RegEnumInline(v, "DAMAGEFLAG_VICTIM_ARMORED", 1);
    RegEnumInline(v, "DAMAGEFLAG_VICTIM_INVINCIBLE", 2);
    RegEnumInline(v, "DAMAGEFLAG_VICTIM_HAS_VORTEX", 4);
    RegEnumInline(v, "DAMAGEFLAG_NOPAIN", 0x10);
    SQPopInline(v);
}
} // namespace DamageFlagConstReg
