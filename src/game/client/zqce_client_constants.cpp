// Client script constants registration.
// @decomp-flags /GA
#include "tier0/platform.h"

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

// @decomp va=0x14077d310 symbol=RegisterClientConstants_14077D310 status=matched name=RegisterClientConstants subsys=client_entities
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

