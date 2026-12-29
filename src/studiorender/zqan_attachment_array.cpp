// Animation: pushes entity attachment entries into a Squirrel array.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct SQRefObj
{
    void** vtable;
    u32 m_nRefCount;
    u32 _pad0c;
};

struct SQObj
{
    u32 m_nType;
    u32 m_nPad04;
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObj* m_pRef;
    };
};

struct SQObjPtr
{
    SQObj obj;
    FORCEINLINE SQObjPtr() {}
    FORCEINLINE SQObjPtr(const SQObj& o)
    {
        obj = o;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE SQObjPtr(const SQObjPtr& o)
    {
        obj = o.obj;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE ~SQObjPtr()
    {
        if (obj.m_nType & 0x08000000u)
        {
            if (--obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObj*)>(obj.m_pRef->vtable[1])(obj.m_pRef);
        }
    }
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObj* m_pStackBase;
    u8 _pad60[0x18];
    s32 m_nTop;
    s32 _pad7c;
    u8 _pad80[0x08];
    SQObj* m_pStack;
    void GrowStack(s32 n);
};

extern "C" SQObj* EntGetObj_1407d9330(void* pEnt);

static FORCEINLINE void AssignObj(SQObj& dst, const SQObj& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObj* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObj*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void PushObj(SQVM* v, const SQObj& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObj(v->m_pStack[nTop], src);
}

static FORCEINLINE void PushObjVal(SQVM* v, SQObjPtr src)
{
    PushObj(v, src.obj);
}


struct Entry { void* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void NewArray_141062040(SQVM*, int);
extern "C" void Append_1410621F0(SQVM*, int);
static FORCEINLINE void* Resolve(u32 h)
{
    if (h != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[h == ~0u ? 65535 : int(u16(h))];
        if (entry.serial == h >> 16)
            return entry.entity;
    }
    return nullptr;
}
struct State
{
    byte reserved[0x16b8];
    u32 first[9];
    u32 second[6];
};
}

// @decomp va=0x1407d03e0 symbol=GetAttachments_1407D03E0 status=cleaned name=GetAttachments_7D03E0 subsys=animation
extern "C" DECOMP_NOINLINE int GetAttachments_1407D03E0(State* self, SQVM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < 9; ++i)
    {
        if (unsigned(i) >= 9)
            continue;
        u32 h = self->first[i];
        void* entity = Resolve(h);
        if (!entity)
            continue;
        if (SQObj* obj = EntGetObj_1407d9330(entity))
        {
            PushObjVal(vm, SQObjPtr(*obj));
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1407d0590 symbol=GetAttachments_1407D0590 status=cleaned name=GetAttachments_7D0590 subsys=animation
extern "C" DECOMP_NOINLINE int GetAttachments_1407D0590(State* self, SQVM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < 6; ++i)
    {
        if (unsigned(i) >= 6)
            continue;
        u32 h = self->second[i];
        void* entity = Resolve(h);
        if (!entity)
            continue;
        if (SQObj* obj = EntGetObj_1407d9330(entity))
        {
            PushObjVal(vm, SQObjPtr(*obj));
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
