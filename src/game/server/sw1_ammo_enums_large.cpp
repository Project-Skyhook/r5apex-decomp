// Server ammo tables registration.
// @decomp-flags /GA
#include "tier0/platform.h"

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

extern "C" EnumTable g_Tables_142393940[2];
extern "C" void InitWeaponTables_140C72720(ScriptVM*);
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

// @decomp va=0x140c729b0 symbol=RegisterAmmoTables_140C729B0 status=cleaned name=RegisterAmmoTables subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterAmmoTables_140C729B0(ScriptVM* script)
{
    InitWeaponTables_140C72720(script);
    SQVM* v = script->vm;
    for (EnumTable& table : g_Tables_142393940)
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
