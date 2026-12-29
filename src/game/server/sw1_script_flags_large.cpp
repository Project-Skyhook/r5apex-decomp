// Server flag names registration.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ServerFlagEnums
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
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

struct SQVM
{
    u8             pad00[0x60];
    void* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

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

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

extern "C" const char* g_WeaponTypeNames_14131B1C0[];
extern "C" const char* g_FlagNames_169509720[];
}
using namespace ServerFlagEnums;

// @decomp va=0x140c71410 symbol=RegisterFlagNames_140C71410 status=cleaned name=RegisterFlagNames subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterFlagNames_140C71410(u16 type, SQVM* v, int count)
{
    for (int i = 0; i < count; ++i)
    {
        const char* name;
        switch (type)
        {
        case 0x90:
            name = g_FlagNames_169509720[i] ? g_FlagNames_169509720[i] : "";
            break;
        case 0x92:
            name = g_WeaponTypeNames_14131B1C0[i];
            break;
        default:
            name = "";
            break;
        }
        SQ_PushString_141061A50(v, name, -1);
        PushIntInline(v, 1u << i);
        SQ_NewSlot_141064250(v, -3);
    }
}
