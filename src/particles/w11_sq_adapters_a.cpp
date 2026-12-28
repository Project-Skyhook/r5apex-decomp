// Side A particles: Squirrel native script adapter functions

#include "tier0/platform.h"
#include <string.h>

struct SQRefObj_W11A
{
    void** vtable;
    u32    m_nRefCount;
    u32    _pad0c;
};

struct SQObj_W11A
{
    u32 m_nType;
    u32 m_nPad04;
    union
    {
        s32           m_nInt;
        f32           m_flVal;
        u64           m_uVal;
        SQRefObj_W11A* m_pRef;
        u8*           m_pStr;
    };
};

struct SQSharedState_W11A
{
    u8    pad00[0x4428];
    void* m_pErrorHandler;
    u8    pad4430[8];
    s32   m_bHasError;
};

struct SQVM_W11A
{
    u8                  pad00[0x58];
    SQObj_W11A*         m_pArgs;
    SQSharedState_W11A* m_pShared;
    u8                  pad68[0x10];
    u32                 m_nTop;
    u32                 pad7c;
    u8                  pad80[0x08];
    SQObj_W11A*         m_pStack;
};

static FORCEINLINE void AssignObj_W11A(SQObj_W11A& dst, const SQObj_W11A& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x08000000u)
    {
        SQRefObj_W11A* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void (*)(SQRefObj_W11A*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE int PushObj_W11A(SQVM_W11A* vm, const SQObj_W11A& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    AssignObj_W11A(vm->m_pStack[top], obj);
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return 1;
    extern void SQ_HandleError_141055B50(void*, SQVM_W11A*);
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

extern "C" void SQ_HandleError_141055B50(void*, SQVM_W11A*);

static FORCEINLINE int Finish_W11A(SQVM_W11A* vm, int count)
{
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return count;
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

struct IMatSystem_W11A
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual int  LookupA(u8 b, const char* pName, int len, void* pCtx); // +0x40
    virtual int  LookupB(const char* pName);                             // +0x48
};

struct EntArray_W11A
{
    u8    pad00[0x3c040];
    void* m_pEnts[1];
};

extern "C"
{
    extern IMatSystem_W11A* g_pMatSys_14d4ec378;
}

// @decomp va=0x140bc9620 symbol=Script_LookupMatB_140bc9620 status=cleaned name=sub_140bc9620 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupMatB_140bc9620(SQVM_W11A* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pArgs[1].m_pStr + 0x40);
    int val;
    if (!name || !*name || (val = g_pMatSys_14d4ec378->LookupB(name)) == 0xFFFF)
        val = 0;
    SQObj_W11A obj;
    obj.m_nType = 0x05000002;
    obj.m_nPad04 = 0;
    obj.m_uVal = 0;
    obj.m_nInt = val;
    return PushObj_W11A(vm, obj);
}

// @decomp va=0x140bc96e0 symbol=Script_LookupMatA_140bc96e0 status=cleaned name=sub_140bc96e0 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupMatA_140bc96e0(SQVM_W11A* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pArgs[1].m_pStr + 0x40);
    SQObj_W11A obj;
    obj.m_nType = 0x05000002;
    obj.m_nPad04 = 0;
    obj.m_uVal = 0;
    obj.m_nInt = g_pMatSys_14d4ec378->LookupA(1, name, -1, nullptr);
    return PushObj_W11A(vm, obj);
}
