// Core Squirrel VM containers, table/array/string methods, and destructors.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct IMemAllocGS2
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct SQRefObjGS2
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjGS2
{
    u32 m_nType;       // +0x00
    u32 m_nPad04;      // +0x04
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjGS2* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQWeakObjGS2
{
    u8 _pad00[0x28];
    u32 m_nType;
    u32 m_nPad;
    u64 m_uVal;
};

struct SQCollectableGS2
{
    void* vtable;                  // +0x00
    u32 m_nRefCount;               // +0x08
    u32 _pad0c;
    SQWeakObjGS2* m_pWeakRef;      // +0x10
    u8 _pad18[0x10];
    SQCollectableGS2* m_pNext;     // +0x28
    SQCollectableGS2* m_pPrev;     // +0x30
    u8* m_pSS;                     // +0x38
}; // size 0x40

struct SQStringGS2 : public SQRefObjGS2
{
    u8 _pad10[0x18];
    void* m_pSS;       // +0x28
    u32 m_nLen;        // +0x30
    u32 _pad34;
    u64 m_nHash;       // +0x38
    char m_szData[1];  // +0x40
};

struct SQVecGS2
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    SQObjGS2* m_pVals; // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQArrayGS2 : public SQCollectableGS2
{
    SQVecGS2 m_Vec;    // +0x40
}; // size 0x58

struct SQTableNodeGS2
{
    SQObjGS2 m_Val;    // +0x00
    SQObjGS2 m_Key;    // +0x10
    s32 m_nNext;       // +0x20
    u16 m_nIterNext;   // +0x24
    u16 m_nIterPrev;   // +0x26
}; // size 0x28

struct SQTableGS2 : public SQCollectableGS2
{
    SQRefObjGS2* m_pDelegate; // +0x40
    SQTableNodeGS2* m_pNodes; // +0x48
    s32 m_nNumNodes;          // +0x50
    s32 m_nUsedNodes;         // +0x54
    s32 m_nFirstFree;         // +0x58
    s32 m_nIterHead;          // +0x5c
    s32 m_nIterTail;          // +0x60
};

struct SQClosureGS2 : public SQCollectableGS2
{
    SQObjGS2 m_Obj40;  // +0x40
    SQObjGS2 m_Obj50;  // +0x50
    SQVecGS2 m_Vec60;  // +0x60
};

struct SQNativeClosureGS2 : public SQCollectableGS2
{
    u64 _pad40;
    u8 m_Sub48[0x18];  // +0x48
    SQVecGS2 m_Vec60;  // +0x60
    u64 _pad78;
    SQObjGS2 m_Obj80;  // +0x80
};

struct SQRefNodeGS2
{
    SQObjGS2 m_Obj;        // +0x00
    u32 m_nRefCount;       // +0x10
    u32 _pad14;
    SQRefNodeGS2* m_pNext; // +0x18
};

struct SQRefTableGS2
{
    s32 m_nNumSlots;       // +0x00
    s32 m_nCount;          // +0x04
    u64 _pad08;
    SQRefNodeGS2* m_pFree; // +0x10
    SQRefNodeGS2** m_ppBuckets; // +0x18
};

struct SQSharedStateGS2
{
    u8 _pad00[0x4048];
    void* m_pStrTable;         // +0x4048
    u8 _pad4050[0x98];
    SQObjGS2 m_ErrHandler;     // +0x40e8
    u8 _pad40f8[0x290];
    void* m_pPrintFunc;        // +0x4388
    s32 (*m_pRandFunc)(s32);   // +0x4390
    u8 _pad4398[0x98];
    s32 m_nBucket;             // +0x4430
    u8 _pad4434[0x0c];
    char* m_pScratch;          // +0x4440
    s32 m_nScratchLen;         // +0x4448
};

struct SQVMGS2
{
    u8 _pad00[0x58];
    SQObjGS2* m_pStackBase;    // +0x58
    SQSharedStateGS2* m_pSS;   // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;                // +0x78
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjGS2* m_pStack;        // +0x88
};

struct SQObjPtrGS2
{
    SQObjGS2 m_Obj;

    __forceinline SQObjPtrGS2() {}
    __forceinline SQObjPtrGS2(const SQObjGS2& o)
    {
        m_Obj = o;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline ~SQObjPtrGS2()
    {
        if (m_Obj.m_nType & 0x8000000u)
        {
            if (--m_Obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS2*)>(m_Obj.m_pRef->vtable[1])(m_Obj.m_pRef);
        }
    }
    __forceinline SQObjPtrGS2& operator=(const SQObjGS2& o)
    {
        if (o.m_nType & 0x8000000u)
            ++o.m_pRef->m_nRefCount;
        if (m_Obj.m_nType & 0x8000000u)
        {
            SQRefObjGS2* pOld = m_Obj.m_pRef;
            m_Obj = o;
            if (--pOld->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS2*)>(pOld->vtable[1])(pOld);
        }
        else
        {
            m_Obj = o;
        }
        return *this;
    }
};

struct SQObjBlock7GS2
{
    SQObjGS2 f[7];
};

struct SQVec70GS2
{
    s32 m_nBucket;          // +0x00
    u32 _pad04;
    SQObjBlock7GS2* m_pVals; // +0x08
    u32 m_nSize;            // +0x10
    u32 m_nAlloc;           // +0x14
};

extern "C" {
extern const SQObjGS2 g_SQNullObj_141948b18;
extern IMemAllocGS2* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern void* g_vtblTable_1414d6248;
extern void* g_vtblClosure_1414d5fb8;
extern void* g_vtblNativeClosure_1414d6160;
extern void* g_vtblArray_1414d5b90;
extern void* g_vtblCollect_1414d5bc0;
extern const char g_szExpectClosure_140fb6028[];

IMemAllocGS2* CreateGlobalMemAlloc_140462930();
void OpDel_14117fcf0(void* pPtr, size_t nSize);
void SQVec_Resize_140b241f0(SQVecGS2* pVec, u32 nNewSize, const SQObjGS2& fill);
s32 sq_throwerror_1410651e0(SQVMGS2* v, const char* pszMsg);
SQObjGS2* SQVec_Realloc_14108d990(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nBucket);
void CopyObjGS2_140b1d2d0(SQObjGS2* pDst, const SQObjGS2* pSrc);
void NativeClosureSubDtor_140b35bd0(void* pSub);
SQTableGS2* SQTable_Alloc_140b1d370(SQSharedStateGS2* pSS, s32 nSize, s32 nBucket);
void SQTable_NewSlot_140b37490(SQTableGS2* pTab, const SQObjGS2* pKey, const SQObjGS2* pVal);
bool SQTable_SetDelegate_140b2d760(SQTableGS2* pTab, SQRefObjGS2* pDel);
void SQTable_AllocNodes_140b36db0(SQTableGS2* pTab, s32 nSize);
s32 ToLower_1411bc5ac(s32 ch);
s32 ToUpper_1411bc5d8(s32 ch);
SQStringGS2* SQStr_Create_140b34c60(void* pStrTab, const char* pBuf, s32 nLen);
}

static __forceinline void AssignObjGS2(SQObjGS2& dst, const SQObjGS2& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjGS2* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS2*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static __forceinline void ReleaseObjGS2(SQObjGS2& o)
{
    if (o.m_nType & 0x8000000u)
    {
        if (--o.m_pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS2*)>(o.m_pRef->vtable[1])(o.m_pRef);
    }
}

static __forceinline void NullObjGS2(SQObjGS2& o)
{
    u32 t = o.m_nType;
    o.m_nType = 0x1000001u;
    o.m_nPad04 = 0;
    if (t & 0x8000000u)
    {
        SQRefObjGS2* pRef = o.m_pRef;
        o.m_uVal = 0;
        if (--pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS2*)>(pRef->vtable[1])(pRef);
    }
    else
    {
        o.m_uVal = 0;
    }
}

static __forceinline void RemoveFromChainGS2(SQCollectableGS2** ppChain, SQCollectableGS2* t)
{
    if (t->m_pPrev)
        t->m_pPrev->m_pNext = t->m_pNext;
    else
        *ppChain = t->m_pNext;
    if (t->m_pNext)
        t->m_pNext->m_pPrev = t->m_pPrev;
    t->m_pNext = nullptr;
    t->m_pPrev = nullptr;
}

static __forceinline void UnlinkCollectGS2(SQCollectableGS2* pObj)
{
    if (static_cast<s32>(pObj->m_nRefCount) >= 0)
        RemoveFromChainGS2(reinterpret_cast<SQCollectableGS2**>(pObj->m_pSS + 0x4288), pObj);
}

static __forceinline void ClearWeakGS2(SQCollectableGS2* pObj)
{
    pObj->vtable = &g_vtblCollect_1414d5bc0;
    if (pObj->m_pWeakRef)
    {
        pObj->m_pWeakRef->m_nType = 0x1000001u;
        pObj->m_pWeakRef->m_nPad = 0;
        pObj->m_pWeakRef->m_uVal = 0;
    }
}

static __forceinline void SQFreeVecGS2(void* pMem, u32 nBytes, s32 nBucket)
{
    g_nMemByBucket_14d4f3900[nBucket] -= nBytes;
    g_nMemTotal_14d4f38f8 -= nBytes;
    IMemAllocGS2* a = g_pMemAlloc_14d40b538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    a->Free(pMem);
}

static __forceinline void DestroyVecGS2(SQVecGS2* pVec)
{
    if (pVec->m_nAlloc)
    {
        for (u32 i = 0; i < pVec->m_nSize; ++i)
            ReleaseObjGS2(pVec->m_pVals[i]);
        u32 nAlloc = pVec->m_nAlloc;
        s32 nBucket = pVec->m_nBucket;
        void* pMem = pVec->m_pVals;
        g_nMemByBucket_14d4f3900[nBucket] -= static_cast<size_t>(nAlloc * 16u);
        g_nMemTotal_14d4f38f8 -= static_cast<size_t>(nAlloc * 16u);
        IMemAllocGS2* a = g_pMemAlloc_14d40b538;
        if (!a)
        {
            a = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14d40b538 = a;
        }
        a->Free(pMem);
        pVec->m_pVals = nullptr;
        pVec->m_nSize = 0;
        pVec->m_nAlloc = 0;
    }
}

static __forceinline u64 HashObjGS2(const SQObjGS2& key)
{
    switch (key.m_nType)
    {
    case 0x1000008u:
    case 0x5000002u:
        return static_cast<s64>(key.m_nInt);
    case 0x5000004u:
        return static_cast<s64>(static_cast<s32>(key.m_flVal));
    case 0x8000010u:
    case 0x8000400u:
        return reinterpret_cast<SQStringGS2*>(key.m_pRef)->m_nHash;
    default:
        return (static_cast<s64>(key.m_uVal) >> 3) ^ static_cast<s64>(static_cast<s32>(key.m_nPad04));
    }
}

static __forceinline void PushObjGS2(SQVMGS2* v, const SQObjGS2& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjGS2(v->m_pStack[nTop], src);
}

static __forceinline void PushObjValGS2(SQVMGS2* v, SQObjPtrGS2 src)
{
    PushObjGS2(v, src.m_Obj);
}










// @decomp va=0x140b359a0 symbol=SQVec70_PushBackGS2 status=cleaned name=sub_140b359a0 subsys=particles
extern "C" SQObjBlock7GS2* SQVec70_PushBackGS2(SQVec70GS2* pVec, const SQObjBlock7GS2& src)
{
    if (pVec->m_nAlloc <= pVec->m_nSize)
    {
        u32 nAlloc = (pVec->m_nSize * 2u) ? (pVec->m_nSize * 2u) : 4u;
        pVec->m_pVals = reinterpret_cast<SQObjBlock7GS2*>(SQVec_Realloc_14108d990(
            pVec->m_pVals, pVec->m_nAlloc * 0x70u, nAlloc * 0x70u, pVec->m_nBucket));
        pVec->m_nAlloc = nAlloc;
    }
    SQObjBlock7GS2* pDst = &pVec->m_pVals[pVec->m_nSize++];
    for (s32 i = 0; i < 7; ++i)
    {
        pDst->f[i] = src.f[i];
        if (pDst->f[i].m_nType & 0x8000000u)
            ++pDst->f[i].m_pRef->m_nRefCount;
    }
    return pDst;
}





// @decomp va=0x140b36e70 symbol=SQTable_RehashGS2 status=cleaned name=sub_140b36e70 subsys=particles
extern "C" void SQTable_RehashGS2(SQTableGS2* pTab, bool bForce)
{
    s32 nOldSize = (pTab->m_nNumNodes < 4) ? 4 : pTab->m_nNumNodes;
    s32 nUsed = pTab->m_nUsedNodes;
    SQTableNodeGS2* pOldNodes = pTab->m_pNodes;
    s32 nNewSize;
    if (nUsed >= nOldSize - nOldSize / 4)
        nNewSize = nOldSize * 2;
    else if (nUsed <= nOldSize / 4 && nOldSize > 4)
        nNewSize = nOldSize / 2;
    else if (bForce)
        nNewSize = nOldSize;
    else
        return;
    SQTable_AllocNodes_140b36db0(pTab, nNewSize);
    s32 i = pTab->m_nIterHead;
    pTab->m_nUsedNodes = 0;
    pTab->m_nIterHead = -1;
    pTab->m_nIterTail = -1;
    while (i != -1)
    {
        SQTableNodeGS2* pNode = &pOldNodes[i];
        SQTable_NewSlot_140b37490(pTab, &pNode->m_Key, &pNode->m_Val);
        s32 nNext = pNode->m_nIterNext;
        ReleaseObjGS2(pNode->m_Key);
        ReleaseObjGS2(pNode->m_Val);
        if (nNext == i)
            break;
        i = nNext;
    }
    u8* pSS = pTab->m_pSS;
    u64* pBucket = &g_nMemByBucket_14d4f3900[*reinterpret_cast<s32*>(pSS + 0x4430)];
    size_t nBytes = static_cast<size_t>(static_cast<u32>(nOldSize) * 40u);
    *pBucket -= nBytes;
    g_nMemTotal_14d4f38f8 -= nBytes;
    IMemAllocGS2* a = g_pMemAlloc_14d40b538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    a->Free(pOldNodes);
}

// @decomp va=0x140b222a0 symbol=SQVM_StrToLowerGS2 status=cleaned name=sub_140b222a0 subsys=particles
extern "C" s32 SQVM_StrToLowerGS2(SQVMGS2* v)
{
    SQObjGS2 arg = *v->m_pStackBase;
    SQStringGS2* pSrc = reinterpret_cast<SQStringGS2*>(arg.m_pRef);
    SQSharedStateGS2* pSS = v->m_pSS;
    s32 nLen = static_cast<s32>(pSrc->m_nLen);
    const char* pChars = pSrc->m_szData;
    if (nLen > 0)
    {
        s32 nCurLen = pSS->m_nScratchLen;
        if (nCurLen < nLen)
        {
            s32 nNew = nLen + (nLen >> 1);
            pSS->m_pScratch = reinterpret_cast<char*>(SQVec_Realloc_14108d990(pSS->m_pScratch, static_cast<u32>(nCurLen), static_cast<u32>(nNew), pSS->m_nBucket));
            pSS->m_nScratchLen = nNew;
        }
    }
    char* pBuf = pSS->m_pScratch;
    for (s32 i = 0; i < nLen; ++i)
        pBuf[i] = static_cast<char>(ToLower_1411bc5ac(pChars[i]));
    SQSharedStateGS2* pSS2 = v->m_pSS;
    SQStringGS2* pStr = SQStr_Create_140b34c60(pSS2->m_pStrTable, pBuf, nLen);
    pStr->m_pSS = pSS2;
    SQObjGS2 o;
    o.m_nType = 0x8000400u;
    o.m_nPad04 = 0;
    o.m_pRef = pStr;
    PushObjValGS2(v, o);
    return 1;
}

// @decomp va=0x140b223e0 symbol=SQVM_StrToUpperGS2 status=cleaned name=sub_140b223e0 subsys=particles
extern "C" s32 SQVM_StrToUpperGS2(SQVMGS2* v)
{
    SQObjGS2 arg = *v->m_pStackBase;
    SQStringGS2* pSrc = reinterpret_cast<SQStringGS2*>(arg.m_pRef);
    SQSharedStateGS2* pSS = v->m_pSS;
    s32 nLen = static_cast<s32>(pSrc->m_nLen);
    const char* pChars = pSrc->m_szData;
    if (nLen > 0)
    {
        s32 nCurLen = pSS->m_nScratchLen;
        if (nCurLen < nLen)
        {
            s32 nNew = nLen + (nLen >> 1);
            pSS->m_pScratch = reinterpret_cast<char*>(SQVec_Realloc_14108d990(pSS->m_pScratch, static_cast<u32>(nCurLen), static_cast<u32>(nNew), pSS->m_nBucket));
            pSS->m_nScratchLen = nNew;
        }
    }
    char* pBuf = pSS->m_pScratch;
    for (s32 i = 0; i < nLen; ++i)
        pBuf[i] = static_cast<char>(ToUpper_1411bc5d8(pChars[i]));
    SQSharedStateGS2* pSS2 = v->m_pSS;
    SQStringGS2* pStr = SQStr_Create_140b34c60(pSS2->m_pStrTable, pBuf, nLen);
    pStr->m_pSS = pSS2;
    SQObjGS2 o;
    o.m_nType = 0x8000400u;
    o.m_nPad04 = 0;
    o.m_pRef = pStr;
    PushObjValGS2(v, o);
    return 1;
}
