// Server entry indices registration.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ServerScriptEnums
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

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

struct Entry
{
    const char* name;
    byte reserved[0x118];
};

extern "C" void Initialize_140C38980(ScriptVM*);
extern "C" Entry* g_Entries_165C4D0E0;
extern "C" int g_Count_165C4D0F8;

}
using namespace ServerScriptEnums;

// @decomp va=0x140c38c80 symbol=RegisterEntryIndices_140C38C80 status=cleaned name=RegisterEntryIndices subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterEntryIndices_140C38C80(ScriptVM* script)
{
    Initialize_140C38980(script);
    SQVM* v = script->vm;
    int count = g_Count_165C4D0F8;
    for (int i = 1; i < count; ++i)
    {
        const char* name = g_Entries_165C4D0E0[i].name;
        SQ_PushString_141061A50(v, name ? name : "", -1);
        PushIntInline(v, i);
        SQ_NewSlot_141064250(v, -3);
    }
}
