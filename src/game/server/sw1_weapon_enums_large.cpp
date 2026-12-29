// Server weapon enums registration.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace WeaponEnums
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

FORCEINLINE void RegisterEntry(SQVM* v, const char* name, s32 value, const char* fullName)
{
    PushStringInline(v, name);
    PushIntInline(v, value);
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding entry '%s'.", fullName);
}

struct WeaponVar
{
    const char* name;
    byte data[24];
};
extern "C" WeaponVar g_Vars_165C41D60[984];

FORCEINLINE void RegisterOutline(SQVM* v, const char* name, s32 value, const char* fullName)
{
    SQ_PushString_141061A50(v, name, -1);
    SQ_PushInteger_141061C70(v, value);
    if (SQ_NewSlot_141064250(v, -3) < 0)
        Error_140464C60("Error adding entry '%s'.", fullName);
}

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
using namespace WeaponEnums;

// @decomp va=0x140c73cb0 symbol=RegisterWeaponEnums status=cleaned name=RegisterWeaponEnums subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterWeaponEnums(ScriptVM* script)
{
    SQVM* v = script->vm;
    PushObj(v, v->m_pSharedState->m_Consts);
    PushStringInline(v, "eWeaponVar");
    SQ_NewTable_141061FB0(v);
    for (int i = 0; i < 984; ++i)
    {
        SQ_PushString_141061A50(v, g_Vars_165C41D60[i].name, -1);
        PushIntInline(v, i);
        if (SQ_NewSlot_141064250(v, -3) < 0)
            Error_140464C60("Error adding '%s' to '%s' table.", g_Vars_165C41D60[i].name, "eWeaponVar");
    }
    EndTable(v, "eWeaponVar");

    PushStringInline(v, "eWeaponFireMode");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "automatic", 0, "eWeaponFireMode.automatic");
    RegisterEntry(v, "offhand", 1, "eWeaponFireMode.offhand");
    RegisterEntry(v, "offhandInstant", 2, "eWeaponFireMode.offhandInstant");
    RegisterEntry(v, "offhandHybrid", 3, "eWeaponFireMode.offhandHybrid");
    RegisterEntry(v, "offhandMelee", 4, "eWeaponFireMode.offhandMelee");
    RegisterEntry(v, "offhandMeleeHybrid", 5, "eWeaponFireMode.offhandMeleeHybrid");
    EndTable(v, "eWeaponFireMode");

    PushStringInline(v, "eActiveInventorySlot");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "mainHand", 0, "eActiveInventorySlot.mainHand");
    RegisterEntry(v, "altHand", 1, "eActiveInventorySlot.altHand");
    RegisterEntry(v, "utility", 2, "eActiveInventorySlot.utility");
    EndTable(v, "eActiveInventorySlot");

    PushStringInline(v, "eWeaponHolsterType");
    SQ_NewTable_141061FB0(v);
    RegisterEntry(v, "defaultHolster", 0, "eWeaponHolsterType.defaultHolster");
    RegisterEntry(v, "rifle", 1, "eWeaponHolsterType.rifle");
    RegisterOutline(v, "pistol", 2, "eWeaponHolsterType.pistol");
    RegisterOutline(v, "antiTitan", 3, "eWeaponHolsterType.antiTitan");
    EndTable(v, "eWeaponHolsterType");

    SQ_PushString_141061A50(v, "eWeaponDamageFalloffType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "linear", 0, "eWeaponDamageFalloffType.linear");
    RegisterOutline(v, "inverse", 1, "eWeaponDamageFalloffType.inverse");
    EndTable(v, "eWeaponDamageFalloffType");

    SQ_PushString_141061A50(v, "eSmartAmmoHudType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "none", 0, "eSmartAmmoHudType.none");
    RegisterOutline(v, "smartPistol", 1, "eSmartAmmoHudType.smartPistol");
    RegisterOutline(v, "rocketLauncher", 2, "eSmartAmmoHudType.rocketLauncher");
    RegisterOutline(v, "homingRockets", 3, "eSmartAmmoHudType.homingRockets");
    RegisterOutline(v, "shoulderRockets", 4, "eSmartAmmoHudType.shoulderRockets");
    RegisterOutline(v, "arcTool", 5, "eSmartAmmoHudType.arcTool");
    RegisterOutline(v, "predatorCannon", 6, "eSmartAmmoHudType.predatorCannon");
    EndTable(v, "eSmartAmmoHudType");

    SQ_PushString_141061A50(v, "eSmartAmmoWeaponType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "bullet", 0, "eSmartAmmoWeaponType.bullet");
    RegisterOutline(v, "homingMissile", 1, "eSmartAmmoWeaponType.homingMissile");
    EndTable(v, "eSmartAmmoWeaponType");

    SQ_PushString_141061A50(v, "eSmartAmmoLockType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "none", 0, "eSmartAmmoLockType.none");
    RegisterOutline(v, "smallType", 1, "eSmartAmmoLockType.smallType");
    RegisterOutline(v, "large", 2, "eSmartAmmoLockType.large");
    RegisterOutline(v, "special", 3, "eSmartAmmoLockType.special");
    RegisterOutline(v, "anyType", 4, "eSmartAmmoLockType.anyType");
    EndTable(v, "eSmartAmmoLockType");

    SQ_PushString_141061A50(v, "eWeaponBallisticType", -1);
    SQ_NewTable_141061FB0(v);
    RegisterOutline(v, "bolt", 0, "eWeaponBallisticType.bolt");
    RegisterOutline(v, "hitscan", 1, "eWeaponBallisticType.hitscan");
    EndTable(v, "eWeaponBallisticType");
    Pop(v);
}
