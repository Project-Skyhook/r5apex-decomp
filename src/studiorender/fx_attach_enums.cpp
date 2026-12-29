// @decomp-flags /GA
#include "tier0/platform.h"

namespace W10FxAttach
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

} // namespace W10FxAttach

using namespace W10FxAttach;

// Registers the FX_PATTACH_* particle attachment enum constants into Squirrel's const table.
// Three push helpers reflect the compiler's inline/mixed/outline emission across entries 0..55.
// @decomp va=0x1407fbdf0 symbol=RegisterFXAttachEnums status=cleaned name=RegisterFXAttachEnums subsys=animation
extern "C" DECOMP_NOINLINE void RegisterFXAttachEnums(SQVM* v)
{
    PushObj(v, v->m_pSharedState->m_Consts);

    RegEnumInline(v, "FX_PATTACH_ABSORIGIN", 0);
    RegEnumInline(v, "FX_PATTACH_ABSORIGIN_FOLLOW", 1);
    RegEnumInline(v, "FX_PATTACH_ABSORIGIN_FOLLOW_NOROTATE", 2);
    RegEnumInline(v, "FX_PATTACH_CUSTOMORIGIN", 3);
    RegEnumInline(v, "FX_PATTACH_CUSTOMORIGIN_FOLLOW", 4);
    RegEnumInline(v, "FX_PATTACH_CUSTOMORIGIN_FOLLOW_NOROTATE", 5);
    RegEnumInline(v, "FX_PATTACH_POINT", 6);
    RegEnumInline(v, "FX_PATTACH_POINT_FOLLOW", 7);
    RegEnumInline(v, "FX_PATTACH_POINT_FOLLOW_NOROTATE", 8);
    RegEnumInline(v, "FX_PATTACH_EYES_FOLLOW", 9);
    RegEnumInline(v, "FX_PATTACH_OVERHEAD_FOLLOW", 10);
    RegEnumInline(v, "FX_PATTACH_WORLDORIGIN", 11);
    RegEnumInline(v, "FX_PATTACH_ROOTBONE_FOLLOW", 12);
    RegEnumInline(v, "FX_PATTACH_EYEANGLES_FOLLOW", 13);

    RegEnumMixed(v, "FX_PATTACH_CAMANGLES_FOLLOW", 14);

    RegEnumOutline(v, "FX_PATTACH_WAYPOINT_VECTOR", 15);
    RegEnumOutline(v, "FX_PATTACH_HEALTH", 16);
    RegEnumOutline(v, "FX_PATTACH_HEAL_TARGET", 17);
    RegEnumOutline(v, "FX_PATTACH_FRIENDLINESS", 18);
    RegEnumOutline(v, "FX_PATTACH_PLAYER_SUIT_POWER", 19);
    RegEnumOutline(v, "FX_PATTACH_PLAYER_GRAPPLE_POWER", 20);
    RegEnumOutline(v, "FX_PATTACH_PLAYER_SHARED_ENERGY", 21);
    RegEnumOutline(v, "FX_PATTACH_PLAYER_SHARED_ENERGY_FRACTION", 22);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_CHARGE_FRACTION", 23);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_SMART_AMMO_LOCK_FRACTION", 24);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_READY_TO_FIRE_FRACTION", 25);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_RELOAD_FRACTION", 26);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_DRYFIRE_FRACTION", 27);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_CLIP_AMMO_FRACTION", 28);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_CLIP_MIN_AMMO_FRACTION", 29);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_REMAINING_AMMO_FRACTION", 30);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_CLIP_AMMO_MAX", 31);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_AMMO_MAX", 32);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_LIFETIME_SHOTS", 33);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_AMMO_REGEN_RATE", 34);
    RegEnumOutline(v, "FX_PATTACH_WEAPON_STOCKPILE_REGEN_FRAC", 35);
    RegEnumOutline(v, "FX_PATTACH_BOOST_METER_FRACTION", 36);
    RegEnumOutline(v, "FX_PATTACH_GLIDE_METER_FRACTION", 37);
    RegEnumOutline(v, "FX_PATTACH_SHIELD_FRACTION", 38);
    RegEnumOutline(v, "FX_PATTACH_STATUS_EFFECT_SEVERITY", 39);
    RegEnumOutline(v, "FX_PATTACH_SCRIPT_NETWORK_VAR", 40);
    RegEnumOutline(v, "FX_PATTACH_SCRIPT_NETWORK_VAR_GLOBAL", 41);
    RegEnumOutline(v, "FX_PATTACH_SCRIPT_NETWORK_VAR_LOCAL_VIEW_PLAYER", 42);
    RegEnumOutline(v, "FX_PATTACH_FRIENDLY_TEAM_SCORE", 43);
    RegEnumOutline(v, "FX_PATTACH_FRIENDLY_TEAM_ROUND_SCORE", 44);
    RegEnumOutline(v, "FX_PATTACH_ENEMY_TEAM_SCORE", 45);
    RegEnumOutline(v, "FX_PATTACH_ENEMY_TEAM_ROUND_SCORE", 46);
    RegEnumOutline(v, "FX_PATTACH_MINIMAP_SCALE", 47);
    RegEnumOutline(v, "FX_PATTACH_SOUND_METER", 48);
    RegEnumOutline(v, "FX_PATTACH_GAME_FULLY_INSTALLED_PROGRESS", 49);
    RegEnumOutline(v, "FX_PATTACH_WAYPOINT_FLOAT", 50);
    RegEnumOutline(v, "FX_PATTACH_TASKLIST_ITEM_FLOAT", 51);
    RegEnumOutline(v, "FX_PATTACH_MINIMAP_ZOOM_SCALE", 52);
    RegEnumOutline(v, "FX_PATTACH_DEATHFIELD_DISTANCE", 53);
    RegEnumOutline(v, "FX_PATTACH_STATUS_EFFECT_TIME_REMAINING", 54);
    RegEnumOutline(v, "FX_PATTACH_BIG_MAP_ZOOM_SCALE", 55);

    SQ_PopConstTable_1410A2700(v);
}
