// @decomp-flags /GA
#include "tier0/platform.h"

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

using namespace InputEntityConstReg;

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

