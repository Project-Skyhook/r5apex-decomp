#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client trace filters, material proxy, and panel factory
// ---------------------------------------------------------------------------

struct TR_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern TR_IMemAlloc* g_pTRMemAlloc;
extern "C" TR_IMemAlloc* TR_CreateGlobalMemAlloc(void);

struct TR_VObj
{
    void* vtbl;
};

struct TR_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

extern TR_VObj* g_pTRWaterLOD;
extern TR_VObj g_TREngineEnts;
extern TR_EntInfo g_TREntList[];
extern int g_nTREnumCount;

static __forceinline u8* TR_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    TR_EntInfo* pInfo = &g_TREntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

static __forceinline u8* TR_GetEntFromHandleEntity(TR_VObj* pHandleEnt)
{
    typedef u8* (__fastcall* GetEntFn)(TR_VObj*);
    return (*(GetEntFn*)((u8*)pHandleEnt->vtbl + 0x30))(pHandleEnt);
}

static __forceinline TR_VObj* TR_LookupHandleEntity(u32 handle)
{
    typedef TR_VObj* (__fastcall* LookupFn)(TR_VObj*, const u32*);
    return (*(LookupFn*)((u8*)g_TREngineEnts.vtbl + 0x28))(&g_TREngineEnts, &handle);
}


extern "C" TR_VObj* TR_ConstructPanel74ED00(void* pMem, void* parent);


extern "C" bool TR_Check824810(void* pOwner, u8* pEnt);
extern "C" bool TR_FilterBase8AE210(void* self, TR_VObj* pHandleEnt, int contentsMask);

// @decomp va=0x140805600 symbol=C_TraceFilterGameMovement_vfunc1 status=cleaned name=C_TraceFilterGameMovement::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterGameMovement_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    if (pEnt && !TR_Check824810(*(void**)(self + 0xd0), pEnt))
        return false;
    return TR_FilterBase8AE210(self, pHandleEnt, contentsMask);
}

extern "C" void TR_Memset(void* p, int val, size_t n);


extern "C" bool TR_Check7F16F0(void* p);


extern "C" bool TR_ShouldHitBase8ADE40(TR_VObj* pHandleEnt, int contentsMask);
extern "C" bool TR_CheckPairs8ADF80(void* pEnt, void* pPass, int contentsMask, int colGroup);
extern "C" bool TR_ShouldHitSimple8ADFF0(TR_VObj* pHandleEnt, void* pPass, void* pIgnore, int contentsMask, int colGroup);


// @decomp va=0x14084f510 symbol=AvoidCrushTraceFilter_Client_vfunc1 status=cleaned name=AvoidCrushTraceFilter_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool AvoidCrushTraceFilter_Client_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    if (!TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x10), *(void**)(self + 0x18), contentsMask, *(int*)(self + 0x20)))
        return false;
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    typedef bool (__fastcall* BoolFn)(void*);
    if (!(*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt) && !(*(BoolFn*)(*(u8**)pEnt + 0x4b8))(pEnt))
        return TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x38), *(void**)(self + 0x28), contentsMask, *(int*)(self + 0x30));
    return false;
}


// @decomp va=0x1408accf0 symbol=C_TraceFilterGroundSurfaceForCharacter_vfunc1 status=cleaned name=C_TraceFilterGroundSurfaceForCharacter::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterGroundSurfaceForCharacter_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    if (pEnt)
    {
        typedef bool (__fastcall* BoolFn)(void*);
        typedef void* (__fastcall* PtrFn)(void*);
        if ((*(BoolFn*)(*(u8**)pEnt + 0x508))(pEnt) || (*(PtrFn*)(*(u8**)pEnt + 0x548))(pEnt))
            return false;
    }
    return TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x10), *(void**)(self + 0x18), contentsMask, *(int*)(self + 0x20));
}

