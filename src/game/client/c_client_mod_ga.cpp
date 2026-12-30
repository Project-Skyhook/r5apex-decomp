// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

// --- Merged from zqce_client_constants.cpp ---
namespace src_m0 {
// Client script constants registration.

namespace ClientScriptConstants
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
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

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

}
using namespace ClientScriptConstants;

extern "C" void SQ_PushString_141061A50(SQVM*, const char*, int);
extern "C" void SQ_PushInteger_141061C70(SQVM*, int);

extern "C" void SQ_PushFloat_141061DA0(SQVM*, float);

// @decomp va=0x14077d310 symbol=RegisterClientConstants_14077D310 status=cleaned name=RegisterClientConstants subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterClientConstants_14077D310(SQVM* vm)
{
    PushObj(vm, vm->m_pSharedState->m_Consts);
    RegEnumInline(vm, "GM_IET_LANDING", 0);
    RegEnumInline(vm, "GM_IET_WALLSLAM", 1);
    RegEnumInline(vm, "GM_IET_WALLSLAM_AIR", 2);
    RegEnumInline(vm, "GM_IET_HUMANFOOTSTEP", 3);
    RegEnumInline(vm, "GM_IET_TITANFOOTSTEP", 4);
    RegEnumInline(vm, "GM_IET_COUNT", 5);
    RegEnumInline(vm, "GM_IET_INVALID", 6);
    RegEnumInline(vm, "CROSSHAIR_STATE_SHOW_ALL", 0);
    RegEnumInline(vm, "CROSSHAIR_STATE_HIT_INDICATORS_ONLY", 1);
    RegEnumInline(vm, "CROSSHAIR_STATE_HIDE_ALL", 2);
    RegEnumInline(vm, "CROSSHAIR_STATE_COUNT", 3);
    RegEnumInline(vm, "VGUI_SCREEN_PASS_WORLD", 0);
    PushStringInline(vm, "VGUI_SCREEN_PASS_VIEWMODEL");
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VGUI_SCREEN_PASS_VIEWMODEL_NOZOOM", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VGUI_SCREEN_PASS_COCKPIT", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VGUI_SCREEN_PASS_HUD", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_CENTER", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_N", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_NE", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_E", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_SE", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_S", -1);
    SQ_PushInteger_141061C70(vm, 5);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_SW", -1);
    SQ_PushInteger_141061C70(vm, 6);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_W", -1);
    SQ_PushInteger_141061C70(vm, 7);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_NEAR_NW", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_N", -1);
    SQ_PushInteger_141061C70(vm, 9);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_NE", -1);
    SQ_PushInteger_141061C70(vm, 10);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_E", -1);
    SQ_PushInteger_141061C70(vm, 11);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_SE", -1);
    SQ_PushInteger_141061C70(vm, 12);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_S", -1);
    SQ_PushInteger_141061C70(vm, 13);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_SW", -1);
    SQ_PushInteger_141061C70(vm, 14);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_W", -1);
    SQ_PushInteger_141061C70(vm, 15);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_FAR_NW", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "MOTS_COUNT", -1);
    SQ_PushInteger_141061C70(vm, 17);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "GIBTYPE_DEATH", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "GIBTYPE_NORMAL", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_DRAW_WORLD", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_DRAW_VIEW_MODEL", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_DRAW_COCKPIT", -1);
    SQ_PushInteger_141061C70(vm, 5);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_DRAW_HUD", -1);
    SQ_PushInteger_141061C70(vm, 6);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_DRAW_POSTEFFECTS", -1);
    SQ_PushInteger_141061C70(vm, 7);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_CODE_TOPO_TARGET_INFO_HUD", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_BADGAMETIME", -1);
    SQ_PushFloat_141061DA0(vm, -1.0000000150474662e+30f);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_BADWALLTIME", -1);
    SQ_PushFloat_141061DA0(vm, 0.0f);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ABSORIGIN_FOLLOW", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_POINT_FOLLOW", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_OVERHEAD_FOLLOW", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_EYEANGLES_FOLLOW", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_CAMANGLES_FOLLOW", -1);
    SQ_PushInteger_141061C70(vm, 5);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_VECTOR", -1);
    SQ_PushInteger_141061C70(vm, 6);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_HEALTH", -1);
    SQ_PushInteger_141061C70(vm, 7);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_HEAL_TARGET", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_FRIENDLINESS", -1);
    SQ_PushInteger_141061C70(vm, 9);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_SUIT_POWER", -1);
    SQ_PushInteger_141061C70(vm, 10);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_GRAPPLE_POWER", -1);
    SQ_PushInteger_141061C70(vm, 11);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_SHARED_ENERGY", -1);
    SQ_PushInteger_141061C70(vm, 12);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_SHARED_ENERGY_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 13);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_CHARGE_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 14);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_SMART_AMMO_LOCK_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 15);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_READY_TO_FIRE_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_RELOAD_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 17);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_DRYFIRE_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 18);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_CLIP_AMMO_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 19);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_CLIP_MIN_AMMO_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 20);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_REMAINING_AMMO_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 21);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_CLIP_AMMO_MAX", -1);
    SQ_PushInteger_141061C70(vm, 22);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_AMMO_MAX", -1);
    SQ_PushInteger_141061C70(vm, 23);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_LIFETIME_SHOTS", -1);
    SQ_PushInteger_141061C70(vm, 24);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_AMMO_REGEN_RATE", -1);
    SQ_PushInteger_141061C70(vm, 25);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_STOCKPILE_REGEN_FRAC", -1);
    SQ_PushInteger_141061C70(vm, 26);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_BOOST_METER_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 27);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_GLIDE_METER_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 28);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SHIELD_FRACTION", -1);
    SQ_PushInteger_141061C70(vm, 29);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_STATUS_EFFECT_SEVERITY", -1);
    SQ_PushInteger_141061C70(vm, 30);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR", -1);
    SQ_PushInteger_141061C70(vm, 31);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_GLOBAL", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_LOCAL_VIEW_PLAYER", -1);
    SQ_PushInteger_141061C70(vm, 33);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_FRIENDLY_TEAM_SCORE", -1);
    SQ_PushInteger_141061C70(vm, 34);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_FRIENDLY_TEAM_ROUND_SCORE", -1);
    SQ_PushInteger_141061C70(vm, 35);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENEMY_TEAM_SCORE", -1);
    SQ_PushInteger_141061C70(vm, 36);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENEMY_TEAM_ROUND_SCORE", -1);
    SQ_PushInteger_141061C70(vm, 37);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MINIMAP_SCALE", -1);
    SQ_PushInteger_141061C70(vm, 38);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SOUND_METER", -1);
    SQ_PushInteger_141061C70(vm, 39);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_GAME_FULLY_INSTALLED_PROGRESS", -1);
    SQ_PushInteger_141061C70(vm, 40);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_FLOAT", -1);
    SQ_PushInteger_141061C70(vm, 41);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_ITEM_FLOAT", -1);
    SQ_PushInteger_141061C70(vm, 42);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MINIMAP_ZOOM_SCALE", -1);
    SQ_PushInteger_141061C70(vm, 43);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_DEATHFIELD_DISTANCE", -1);
    SQ_PushInteger_141061C70(vm, 44);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_STATUS_EFFECT_TIME_REMAINING", -1);
    SQ_PushInteger_141061C70(vm, 45);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_BIG_MAP_ZOOM_SCALE", -1);
    SQ_PushInteger_141061C70(vm, 46);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MINIMAP_FLAGS", -1);
    SQ_PushInteger_141061C70(vm, 47);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MINIMAP_CUSTOM_STATE", -1);
    SQ_PushInteger_141061C70(vm, 48);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TEAM_RELATION_VIEWPLAYER", -1);
    SQ_PushInteger_141061C70(vm, 49);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TEAM_RELATION_CLIENTPLAYER", -1);
    SQ_PushInteger_141061C70(vm, 50);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_INT", -1);
    SQ_PushInteger_141061C70(vm, 51);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_GLOBAL_INT", -1);
    SQ_PushInteger_141061C70(vm, 52);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_LOCAL_VIEW_PLAYER_INT", -1);
    SQ_PushInteger_141061C70(vm, 53);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_INT", -1);
    SQ_PushInteger_141061C70(vm, 54);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_ITEM_INT", -1);
    SQ_PushInteger_141061C70(vm, 55);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_ITEM_PACKEDFIELDS", -1);
    SQ_PushInteger_141061C70(vm, 56);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_BITFIELD", -1);
    SQ_PushInteger_141061C70(vm, 57);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_OBJECTIVE_PACKED_INT", -1);
    SQ_PushInteger_141061C70(vm, 58);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MIC_STATUS", -1);
    SQ_PushInteger_141061C70(vm, 59);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_AMMO_POOL", -1);
    SQ_PushInteger_141061C70(vm, 60);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_TEAM_MEMBER_INDEX", -1);
    SQ_PushInteger_141061C70(vm, 61);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SQUADID", -1);
    SQ_PushInteger_141061C70(vm, 62);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_HEALTH_INT", -1);
    SQ_PushInteger_141061C70(vm, 63);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_HEALTHMAX_INT", -1);
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_LAST_FIRED_TIME", -1);
    SQ_PushInteger_141061C70(vm, 65);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_MINIMAP_THREAT_SECTOR", -1);
    SQ_PushInteger_141061C70(vm, 66);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_GAMETIME", -1);
    SQ_PushInteger_141061C70(vm, 67);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_ITEM_GAMETIME", -1);
    SQ_PushInteger_141061C70(vm, 68);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_NOTIFY_GAMETIME", -1);
    SQ_PushInteger_141061C70(vm, 69);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_MENU_ICON", -1);
    SQ_PushInteger_141061C70(vm, 70);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_HUD_ICON", -1);
    SQ_PushInteger_141061C70(vm, 71);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_IMAGE", -1);
    SQ_PushInteger_141061C70(vm, 72);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_STRING", -1);
    SQ_PushInteger_141061C70(vm, 73);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_ENTITY_PLAYERNAME", -1);
    SQ_PushInteger_141061C70(vm, 74);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_TASKLIST_ITEM_STRING", -1);
    SQ_PushInteger_141061C70(vm, 75);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_NAME_STRING", -1);
    SQ_PushInteger_141061C70(vm, 76);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENT_OWNER_PLAYERNAME", -1);
    SQ_PushInteger_141061C70(vm, 77);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_BOOL", -1);
    SQ_PushInteger_141061C70(vm, 78);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_SCRIPT_NETWORK_VAR_GLOBAL_BOOL", -1);
    SQ_PushInteger_141061C70(vm, 79);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENT_IN_REALM_BOOL", -1);
    SQ_PushInteger_141061C70(vm, 80);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENT_HAS_USE_PROMPT_FOCUS", -1);
    SQ_PushInteger_141061C70(vm, 81);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_PLAYER_HAS_USE_PROMPT", -1);
    SQ_PushInteger_141061C70(vm, 82);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_CAN_SHOW_RELOAD_PROMPT", -1);
    SQ_PushInteger_141061C70(vm, 83);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_ENT_IS_OWNED_BY_VIEWPLAYER", -1);
    SQ_PushInteger_141061C70(vm, 84);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_FOCUS_ENT_IS_FOCUSED", -1);
    SQ_PushInteger_141061C70(vm, 85);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_ENTITY_IS_SET", -1);
    SQ_PushInteger_141061C70(vm, 86);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WAYPOINT_ENTITY_IS_VIEWPLAYER", -1);
    SQ_PushInteger_141061C70(vm, 87);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_ZIPLINE_GRENADE_HAS_VALID_SPOT", -1);
    SQ_PushInteger_141061C70(vm, 88);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_WEAPON_IS_DISABLED", -1);
    SQ_PushInteger_141061C70(vm, 89);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_NET_ISSUE_PACKETLOSS", -1);
    SQ_PushInteger_141061C70(vm, 90);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_NET_ISSUE_CONGESTION", -1);
    SQ_PushInteger_141061C70(vm, 91);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_NET_ISSUE_LATENCY", -1);
    SQ_PushInteger_141061C70(vm, 92);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_NET_ISSUE_PREDICTION_ERROR", -1);
    SQ_PushInteger_141061C70(vm, 93);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_GAME_HAS_NON_FULLY_INSTALLED_ASSETS_LOADED", -1);
    SQ_PushInteger_141061C70(vm, 94);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_GAME_CURSOR_POSITION", -1);
    SQ_PushInteger_141061C70(vm, 95);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_BIG_MAP_ZOOM_ANCHOR", -1);
    SQ_PushInteger_141061C70(vm, 96);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "RUI_TRACK_FADE_PARAMS_RGBA", -1);
    SQ_PushInteger_141061C70(vm, 97);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "PIP_MONITOR_START_INDEX", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "PIP_NUM_MONITORS", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "PIP_SNAPSHOT_START_INDEX", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "PIP_NUM_SNAPSHOTS", -1);
    SQ_PushInteger_141061C70(vm, 10);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "PIP_INVALID", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);

    u32 top = vm->m_nTop - 1;
    vm->m_nTop = top;
    SQObject& slot = vm->m_pStack[top];
    if (slot.m_Type & 0x08000000)
    {
        SQRefCounted* old = slot.m_pRef;
        slot.m_Type = 0x01000001;
        slot.m_Pad04 = 0;
        slot.m_Raw64 = 0;
        if (!--old->m_nRefCount)
            old->Release();
    }
    else
    {
        slot.m_Type = 0x01000001;
        slot.m_Pad04 = 0;
        slot.m_Raw64 = 0;
    }
    return 0;
}
} // namespace src_m0

// --- Merged from zqce_register_ammo_tables_8e35c0.cpp ---
namespace src_m1 {
// Client weapons: registers ammo enum tables in the Squirrel VM.

namespace AmmoEnums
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
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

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

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
    byte reserved[0x28];
    byte context;
};

struct EnumValues
{
    u16 count;
    const char* names[1];
};

struct EnumTable
{
    const char* name;
    byte reserved[10];
    byte mask;
    EnumValues* values;
};

extern "C" EnumTable g_Tables_14232ACD0[2];
extern "C" void InitWeaponTables_1408E3340(ScriptVM*);
extern "C" void SetTableName_141063790(SQVM*, const char*);

FORCEINLINE void Pop(SQVM* v)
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

}
using namespace AmmoEnums;

// @decomp va=0x1408e35c0 symbol=RegisterAmmoTables_1408E35C0 status=cleaned name=RegisterAmmoTables subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterAmmoTables_1408E35C0(ScriptVM* script)
{
    InitWeaponTables_1408E3340(script);
    SQVM* v = script->vm;
    for (EnumTable& table : g_Tables_14232ACD0)
    {
        if (!((table.mask >> script->context) & 1))
            continue;
        PushObj(v, v->m_pSharedState->m_Consts);
        SQ_PushString_141061A50(v, table.name, -1);
        SQ_NewTable_141061FB0(v);
        SetTableName_141063790(v, table.name);
        for (size_t i = 0; i < table.values->count; ++i)
        {
            const char* name = table.values->names[i];
            SQ_PushString_141061A50(v, name, -1);
            PushIntInline(v, int(i));
            if (SQ_NewSlot_141064250(v, -3) < 0)
                Error_140464C60("Error adding '%s' to '%s' table.", name, table.name);
        }
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to const table.", table.name);
        Pop(v);
    }
}
} // namespace src_m1

// --- Merged from zqce_status_effects.cpp ---
namespace src_m2 {
// Client status effects registration.

namespace ClientStatusEnums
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
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);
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

extern "C" void SQ_NewTable_141061FB0(SQVM*);
extern "C" void Error_140464C60(const char*, ...);

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

extern "C" int g_EffectCount_14D4D96B4;
struct Effect { const char* name; byte pad[32]; };
extern "C" Effect g_EffectNames_1685ACBE0[];
extern "C" void InitStatusEffects_14089BE80(ScriptVM*);

FORCEINLINE void EndTable(SQVM* v, const char* name)
{
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding '%s' to const table.", name);
}

FORCEINLINE void Pop(SQVM* v)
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

}
using namespace ClientStatusEnums;

// @decomp va=0x14089c690 symbol=RegisterStatusEffects_14089C690 status=cleaned name=RegisterStatusEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterStatusEffects_14089C690(ScriptVM* script)
{
    InitStatusEffects_14089BE80(script);
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "eStatusEffect");
    SQ_NewTable_141061FB0(v);
    for (int i = 0; i < g_EffectCount_14D4D96B4; ++i)
    {
        const char* name = g_EffectNames_1685ACBE0[i].name;
        SQ_PushString_141061A50(v, name, -1);
        PushIntInline(v, i);
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to '%s' table.", name, "eStatusEffect");
    }
    EndTable(v, "eStatusEffect");
    Pop(v);
}
} // namespace src_m2

// --- Merged from zqce_tree_sentinels.cpp ---
namespace src_m3 {
// CUtlRBTree sentinel link accessor instantiations used by client containers.

using namespace UtlTree;

namespace
{
// Each specialization has a black sentinel with no payload.
template<typename Index>
struct TreeSentinel
{
    Index left, right, parent, color;

    TreeSentinel()
    {
        _ReadWriteBarrier();
        left = Index(-1);
        right = Index(-1);
        parent = Index(-1);
        color = 1;
    }
};
}

extern "C" RBNode<u16, 24>* g_Nodes_142327DE8;

// @decomp va=0x1409015c0 symbol=TreeLinks_1409015C0 status=cleaned name=sub_1409015c0 subsys=client_entities
extern "C" DECOMP_NOINLINE RBNode<u16, 24>* TreeLinks_1409015C0(CUtlRBTree<u16, 24>* , u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &g_Nodes_142327DE8[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

// @decomp va=0x140911cb0 symbol=TreeLinks_140911CB0 status=cleaned name=sub_140911cb0 subsys=client_entities
extern "C" DECOMP_NOINLINE RBNode<u16, 64>* TreeLinks_140911CB0(CUtlRBTree<u16, 64>* tree, u16 index)
{
    static TreeSentinel<u16> invalid;
    if (index != u16(-1))
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 64>*>(&invalid);
}
} // namespace src_m3

// --- Merged from zqui_hud_recv.cpp ---
namespace src_m4 {
// Client network: RecvTable initialization for DT_PortalPointPush and DT_InfoPlacementHelper.

namespace HudRecv
{
struct RecvTable
{
    byte pad[0x4bc];
    int m_nClassSize;
};

using RecvVarProxyFn = void (*)();

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, struct RecvProp*, int, const char*);

extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" RecvTable Base_141F303B0;
extern "C" RecvTable Recv_142334260;
extern "C" RecvTable Recv_142333D40;

struct RecvProp
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    RecvTable* table;
    const char* name;
    byte reserved[24];
    RecvVarProxyFn proxy, tableProxy;
    int stride, count;
    void* owner;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, sizeof(RecvProp));
        count = 1;
        stride = -1;
    }

    FORCEINLINE RecvProp(const char* label, int kind, int at, int width, RecvVarProxyFn fn = nullptr, int options = 0)
    {
        Reset();
        if (kind == 4)
        {
            flags = 0;
            offset = at;
            type = kind;
            name = label;
            bits = 0;
            length = options;
            proxy = fn;
            return;
        }
        if (!at)
        {
            flags = 0;
            size = width;
            name = label;
            type = kind;
            offset = at;
            extra = 0;
            bits = 0;
            proxy = fn;
            return;
        }
        name = label;
        if (!kind || kind == 7)
        {
            flags = 0;
            extra = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        bits = options;
        proxy = fn;
    }

    FORCEINLINE RecvProp(const char* label, RecvTable* base, int at, bool isBase = false, RecvVarProxyFn fn = Proxy_1405A8010)
    {
        Reset();
        if (!isBase)
        {
            tableProxy = fn;
            table = base;
            offset = at;
            flags = 0;
            name = label;
            type = 10;
            bits = 0;
            return;
        }
        tableProxy = fn;
        offset = at;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
        table = base;
    }
};
}
using namespace HudRecv;


// @decomp va=0x140951950 symbol=Init_DT_PortalPointPush status=cleaned name=ClientClassInit<DT_PortalPointPush> subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Init_DT_PortalPointPush()
{
    Recv_142334260.m_nClassSize = 0xa40;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0, 4 },
        { "DT_PortalPointPush", &Base_141F303B0, 0, true },
        { "m_bEnabled", 0, 0xa00, 1, Proxy_1405A7E00 },
        { "m_flMagnitude", 1, 0xa04, 4 },
        { "m_flRadius", 1, 0xa08, 4 },
        { "m_flInnerRadius", 1, 0xa0c, 4 },
        { "m_flConeOfInfluence", 1, 0xa10, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_142334260, props + 1, 6, "DT_PortalPointPush");
    return 1;
}

// @decomp va=0x140951260 symbol=Init_DT_InfoPlacementHelper status=cleaned name=ClientClassInit<DT_InfoPlacementHelper> subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Init_DT_InfoPlacementHelper()
{
    Recv_142333D40.m_nClassSize = 0xa40;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0, 4 },
        { "m_localOrigin", 2, 4, 12, nullptr, 16 },
        { "m_localAngles", 2, 0x428, 12, nullptr, 2 },
        { "moveparent", 0, 0x1c, 4, Proxy_140744890, 16 },
        { "m_parentAttachmentType", 0, 0x7ec, 4 },
        { "m_parentAttachmentIndex", 0, 0x7f0, 4 },
        { "m_parentAttachmentHitbox", 0, 0x7f4, 4 },
        { "m_parentAttachmentModel", 0, 0x7f8, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_142333D40, props + 1, 7, "DT_InfoPlacementHelper");
    return 1;
}
} // namespace src_m4
