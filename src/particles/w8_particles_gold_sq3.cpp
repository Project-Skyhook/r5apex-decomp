// Core Squirrel VM value conversion, string slicing, array construction, and destructors.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct IMemAllocGS3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct SQRefObjGS3
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjGS3
{
    u32 m_nType;       // +0x00
    u32 m_nPad04;      // +0x04
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjGS3* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQWeakObjGS3
{
    u8 _pad00[0x28];
    u32 m_nType;
    u32 m_nPad;
    u64 m_uVal;
};

struct SQCollectableGS3
{
    void* vtable;                  // +0x00
    u32 m_nRefCount;               // +0x08
    u32 _pad0c;
    SQWeakObjGS3* m_pWeakRef;      // +0x10
    s32 m_nBucket;                 // +0x18
    u32 _pad1c;
    u64 _pad20;
    SQCollectableGS3* m_pNext;     // +0x28
    SQCollectableGS3* m_pPrev;     // +0x30
    u8* m_pSS;                     // +0x38
}; // size 0x40

struct SQStringGS3 : public SQRefObjGS3
{
    u8 _pad10[0x18];
    void* m_pSS;       // +0x28
    u32 m_nLen;        // +0x30
    u32 _pad34;
    u64 m_nHash;       // +0x38
    char m_szData[1];  // +0x40
};

struct SQVecGS3
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    SQObjGS3* m_pVals; // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQArrayGS3 : public SQCollectableGS3
{
    SQVecGS3 m_Vec;    // +0x40
}; // size 0x58

struct SQStackSnapGS3 : public SQCollectableGS3
{
    s32 m_nCount;      // +0x40
    u32 _pad44;
    SQObjGS3 m_Vals[1]; // +0x48
};

struct SQStructDefGS3 : public SQCollectableGS3
{
    SQObjGS3 m_Obj40;  // +0x40
    u8 m_Sub50[0x18];  // +0x50
    SQObjGS3 m_Obj68;  // +0x68
    SQVecGS3 m_Vec78;  // +0x78
};

struct SQSharedStateGS3
{
    char m_RingLog[64][0x100]; // +0x0000..+0x3fff
    u32 m_nRingIdx;            // +0x4000
    u8 m_bShuttingDown;        // +0x4004
    u8 _pad4005[0x43];
    void* m_pStrTable;         // +0x4048
    u8 _pad4050[0x48];
    u8 m_bFlag4098;            // +0x4098
    u8 _pad4099[0x07];
    SQObjGS3 m_Obj40A0;        // +0x40a0
    SQObjGS3 m_Obj40B0;        // +0x40b0
    u8 _pad40c0[0x1c8];
    SQCollectableGS3* m_pGCChain; // +0x4288
    u8 _pad4290[0x1a0];
    s32 m_nBucket;             // +0x4430
};

struct SQVMGS3
{
    u8 _pad00[0x54];
    u32 m_nStackBaseIdx;       // +0x54
    SQObjGS3* m_pStackBase;    // +0x58
    SQSharedStateGS3* m_pSS;   // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;                // +0x78
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjGS3* m_pStack;        // +0x88
    u8 _pad90[0x50];
    SQObjGS3 m_RootTable;      // +0xe0
    SQObjGS3 m_LastError;      // +0xf0
};

struct SQObjPtrGS3
{
    SQObjGS3 m_Obj;

    __forceinline SQObjPtrGS3() {}
    __forceinline SQObjPtrGS3(const SQObjGS3& o)
    {
        m_Obj = o;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline ~SQObjPtrGS3()
    {
        if (m_Obj.m_nType & 0x8000000u)
        {
            if (--m_Obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS3*)>(m_Obj.m_pRef->vtable[1])(m_Obj.m_pRef);
        }
    }
};

extern "C" {
extern IMemAllocGS3* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern void* g_vtblSnap_1414d61b8;
extern void* g_vtblCollect_1414d5bc0;
extern const char g_szCantInt_140fd57d0[];
extern const char g_szCantFloat_140fd5820[];
extern const f32 g_flOne_1415bb7f0;
extern const char g_szBadType_140fd5b30[];
extern const char g_szType3_1413349f8[];
extern const char g_szType2_140fd5b48[];
extern const char g_szType1_140fd5b58[];
extern const char g_szType0_140fd5b60[];
extern const char g_szCmpErr_140fd56d0[];
extern const char g_szWrongRange_140fd57b8[];
extern const char g_szOutRange_140fd57a0[];
extern const char g_szTypeFmt_141325d40[];
extern const char g_szTypeStr_140fb33e8[];

IMemAllocGS3* CreateGlobalMemAlloc_140462930();
s32 sq_throwerror_1410651e0(SQVMGS3* v, const char* pszMsg);
bool SQStr_ToNumber_140b1db80(const char* pszStr, SQObjGS3* pOut);
void SQVM_PushFloatStr_140b1d320(SQVMGS3* v, SQObjGS3* pObj);
SQStringGS3* SQStr_Create_140b34c60(void* pStrTab, const char* pBuf, s32 nLen);
bool SQVM_DefaultCmp_14109aae0(SQVMGS3* v, const SQObjGS3* a, const SQObjGS3* b, s32* pRes);
s32 SQVM_Call_141065280(SQVMGS3* v, s32 nArgs, s32 bRet, s32 bRaise);
void SQVM_RaiseFmt_1410833a0(SQVMGS3* v, const char* pszFmt, ...);
void SQVM_SetTop_1410641b0(SQVMGS3* v, s32 nTop);
s32 SQObj_GetLen_1410615d0(SQVMGS3* v, SQObjGS3* pObj);
s32 sq_gettop_141063f90(SQVMGS3* v);
void sq_pushstring_141061a50(SQVMGS3* v, const char* pszStr, s32 nLen);
s32 sq_get_141064850(SQVMGS3* v, s32 nIdx);
u8* SQTable_NewSlot_140b34650(void* pTab, SQObjGS3* pKey, void* pOut, void* pExtra, u8 bFlag);
SQArrayGS3* SQArray_Alloc_140b1d460(SQSharedStateGS3* pSS, s32 nSize);
void SQVec_Resize_140b241f0(SQVecGS3* pVec, u32 nNewSize, const SQObjGS3& fill);
void SQArray_Init_140b1d8c0(SQArrayGS3* pArr);
void sq_checktype_141063980(SQVMGS3* v, s32 nIdx);
void SQVM_Throw_14109aed0(SQVMGS3* v, SQObjGS3* pSrc, SQObjGS3* pOut);
void MemCpy_1411bd6d0(void* dst, const void* src, size_t n);
}

static __forceinline void AssignObjGS3(SQObjGS3& dst, const SQObjGS3& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjGS3* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS3*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static __forceinline void ReleaseObjGS3(SQObjGS3& o)
{
    if (o.m_nType & 0x8000000u)
    {
        if (--o.m_pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS3*)>(o.m_pRef->vtable[1])(o.m_pRef);
    }
}

static __forceinline void NullObjGS3(SQObjGS3& o)
{
    u32 t = o.m_nType;
    o.m_nType = 0x1000001u;
    o.m_nPad04 = 0;
    if (t & 0x8000000u)
    {
        SQRefObjGS3* pRef = o.m_pRef;
        o.m_uVal = 0;
        if (--pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS3*)>(pRef->vtable[1])(pRef);
    }
    else
    {
        o.m_uVal = 0;
    }
}

static __forceinline void PushObjGS3(SQVMGS3* v, const SQObjGS3& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjGS3(v->m_pStack[nTop], src);
}

static __forceinline void PushObjValGS3(SQVMGS3* v, SQObjPtrGS3 src)
{
    PushObjGS3(v, src.m_Obj);
}

static __forceinline void PushIntGS3(SQVMGS3* v, s32 nVal)
{
    SQObjGS3 o;
    o.m_nType = 0x5000002u;
    o.m_nPad04 = 0;
    o.m_uVal = 0;
    o.m_nInt = nVal;
    PushObjGS3(v, o);
}

static __forceinline void PushFloatGS3(SQVMGS3* v, f32 flVal)
{
    SQObjGS3 o;
    o.m_nType = 0x5000004u;
    o.m_nPad04 = 0;
    o.m_uVal = 0;
    o.m_flVal = flVal;
    PushObjGS3(v, o);
}

static __forceinline void PopObjGS3(SQVMGS3* v)
{
    NullObjGS3(v->m_pStack[--v->m_nTop]);
}








// @decomp va=0x140b1ec10 symbol=SQVM_NewArrayGS3 status=cleaned name=sub_140b1ec10 subsys=particles
extern "C" s32 SQVM_NewArrayGS3(SQVMGS3* v)
{
    s32 nArgs = static_cast<s32>(v->m_nTop - v->m_nStackBaseIdx);
    SQObjGS3* pBase = v->m_pStackBase;
    SQArrayGS3* pArr;
    if (nArgs > 2)
    {
        pArr = SQArray_Alloc_140b1d460(v->m_pSS, 0);
        s32 nLen = (pBase[1].m_nType == 0x5000004u) ? static_cast<s32>(pBase[1].m_flVal) : pBase[1].m_nInt;
        SQVec_Resize_140b241f0(&pArr->m_Vec, static_cast<u32>(nLen), v->m_pStackBase[2]);
        SQArray_Init_140b1d8c0(pArr);
    }
    else
    {
        s32 nLen = (pBase[1].m_nType == 0x5000004u) ? static_cast<s32>(pBase[1].m_flVal) : pBase[1].m_nInt;
        pArr = SQArray_Alloc_140b1d460(v->m_pSS, nLen);
    }
    SQObjGS3 o;
    o.m_nType = 0x8000040u;
    o.m_nPad04 = 0;
    o.m_pRef = reinterpret_cast<SQRefObjGS3*>(pArr);
    PushObjValGS3(v, o);
    return 1;
}

// @decomp va=0x140b1e570 symbol=SQVM_RingLogGS3 status=cleaned name=sub_140b1e570 subsys=particles
extern "C" s32 SQVM_RingLogGS3(SQVMGS3* v)
{
    sq_checktype_141063980(v, 2);
    SQObjGS3* pTop = &v->m_pStack[v->m_nTop - 1];
    const char* pszMsg;
    if (pTop->m_nType != 0x8000010u)
    {
        SQObjPtrGS3 tmp;
        tmp.m_Obj.m_nType = 0x1000001u;
        tmp.m_Obj.m_nPad04 = 0;
        tmp.m_Obj.m_uVal = 0;
        SQVM_Throw_14109aed0(v, pTop, &tmp.m_Obj);
        SQVM_RaiseFmt_1410833a0(v, g_szTypeFmt_141325d40, g_szTypeStr_140fb33e8, reinterpret_cast<SQStringGS3*>(tmp.m_Obj.m_pRef)->m_szData);
    }
    else
    {
        pszMsg = reinterpret_cast<SQStringGS3*>(pTop->m_pRef)->m_szData;
    }
    SQSharedStateGS3* pSS = v->m_pSS;
    char* pDst = pSS->m_RingLog[pSS->m_nRingIdx];
    MemCpy_1411bd6d0(pDst, pszMsg, 0x100);
    pDst[0xff] = 0;
    pSS->m_nRingIdx = (pSS->m_nRingIdx + 1) & 0x3fu;
    return 0;
}
