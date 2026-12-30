// Squirrel VM table, array, string, GC mark, and container routines.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

// --- particles_gold_sq ---
namespace detail_particles_gold_sq
{
// Squirrel VM object, table, array, and weak-reference helpers.


struct SQRefObjGS
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjGS
{
    u32 m_nType;       // +0x00
    u32 m_nPad04;      // +0x04
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjGS* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQStringGS : public SQRefObjGS
{
    u8 _pad10[0x18];
    void* m_pSS;       // +0x28
    u32 m_nLen;        // +0x30
    u32 _pad34;
    u64 m_nHash;       // +0x38
    char m_szData[1];  // +0x40
};

struct SQWeakRefGS : public SQRefObjGS
{
    u8 _pad10[0x18];
    SQObjGS m_Obj;     // +0x28
};

struct SQRefHolderGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    SQRefObjGS* m_pObj; // +0x40
};

struct SQArrayGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    s32 m_nBucket;     // +0x40
    u32 _pad44;
    SQObjGS* m_pVals;  // +0x48
    s32 m_nSize;       // +0x50
    s32 m_nAlloc;      // +0x54
};

struct SQVecGS
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    SQObjGS* m_pVals;  // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQTableNodeGS
{
    SQObjGS m_Val;     // +0x00
    SQObjGS m_Key;     // +0x10
    s32 m_nNext;       // +0x20
    u16 m_nIterNext;   // +0x24
    u16 m_nIterPrev;   // +0x26
}; // size 0x28

struct SQTableGS : public SQRefObjGS
{
    u8 _pad10[0x30];
    SQRefObjGS* m_pDelegate; // +0x40
    SQTableNodeGS* m_pNodes; // +0x48
    s32 m_nNumNodes;         // +0x50
    s32 m_nUsedNodes;        // +0x54
    s32 m_nFirstFree;        // +0x58
    s32 m_nIterHead;         // +0x5c
    s32 m_nIterTail;         // +0x60
};

struct SQVMGS
{
    u8 _pad00[0x58];
    SQObjGS* m_pStackBase;   // +0x58
    u8* m_pSS;               // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;              // +0x78
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjGS* m_pStack;       // +0x88
    u8 _pad90[0x70];
    SQObjGS m_Lasterror;     // +0x100
};

struct SQObjPtrGS
{
    SQObjGS m_Obj;

    __forceinline SQObjPtrGS() {}
    __forceinline SQObjPtrGS(const SQObjGS& o)
    {
        m_Obj = o;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline SQObjPtrGS(const SQObjPtrGS& o)
    {
        m_Obj = o.m_Obj;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline ~SQObjPtrGS()
    {
        if (m_Obj.m_nType & 0x8000000u)
        {
            if (--m_Obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(m_Obj.m_pRef->vtable[1])(m_Obj.m_pRef);
        }
    }
    __forceinline SQObjPtrGS& operator=(const SQObjGS& o)
    {
        if (o.m_nType & 0x8000000u)
            ++o.m_pRef->m_nRefCount;
        if (m_Obj.m_nType & 0x8000000u)
        {
            SQRefObjGS* pOld = m_Obj.m_pRef;
            m_Obj = o;
            if (--pOld->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(pOld->vtable[1])(pOld);
        }
        else
        {
            m_Obj = o;
        }
        return *this;
    }
    __forceinline SQObjPtrGS& operator=(const SQObjPtrGS& o)
    {
        return (*this = o.m_Obj);
    }
};

extern "C" {
extern const SQObjGS g_SQNullObj_142348B20;
extern const char g_szExpectClosure_1414D5608[];
extern const char g_szArrayEmpty_140fd5708[];
extern const char g_szWeakRefFmt_1415b5d40[];
extern const char g_szTypeErr_141325e28[];
extern const char g_szExpectWeak_1415b6138[];

s32 SQVM_Call_141065280(SQVMGS* v, s32 nArgs, s32 bRet, s32 bRaise);
SQObjGS* EntGetObj_140b5eb70(void* pEnt);
s32 sq_throwerror_1410651e0(SQVMGS* v, const char* pszMsg);
void SQVM_Throw_14109aed0(SQVMGS* v, SQObjGS* pSrc, SQObjGS* pOut);
void SQVM_RaiseFmt_1410833a0(SQVMGS* v, const char* pszFmt, const char* pszType, const char* pszStr);
void SQArray_Notify_140b1d920(SQObjGS* pObj);
void sq_poptop_1410617d0(SQVMGS* v);
void SQTable_DelRef_140b34440(void* pTab, SQObjGS* pKey);
u8* SQTable_NewSlot_140b34650(void* pTab, SQObjGS* pKey, void* pOut, void* pExtra, u8 bFlag);
void sq_newarray_141062040(SQVMGS* v, s32 nSize);
void sq_arrayappend_1410621f0(SQVMGS* v, s32 nIdx);
s32 SQObj_GetLen_1410615d0(SQVMGS* v, SQObjGS* pObj);
SQStringGS* SQStr_Create_140b34c60(void* pStrTab, const char* pBuf, s32 nLen);
bool SQArray_Slice_140b20560(SQVMGS* v, SQObjGS* pArr, s32 nStart, s32 nEnd, s32 nMode);
SQObjGS* SQVec_Realloc_14108d990(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nBucket);
void SQTable_Clear_140b37b00(SQTableGS* pTab);
void SQVec_Resize_140b241f0(SQVecGS* pVec, u32 nNewSize, const SQObjGS& fill);
}

static __forceinline void AssignObjGS(SQObjGS& dst, const SQObjGS& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjGS* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static __forceinline void PushObjGS(SQVMGS* v, const SQObjGS& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjGS(v->m_pStack[nTop], src);
}

static __forceinline void PushObjValGS(SQVMGS* v, SQObjPtrGS src)
{
    PushObjGS(v, src.m_Obj);
}


// @decomp va=0x140b208f0 symbol=SQArray_Sort_140B208F0 status=cleaned name=SQArray_Sort subsys=particles
extern "C" DECOMP_NOINLINE int SQArray_Sort_140B208F0(SQVMGS* vm)
{
    int result = -1;
    SQObjPtrGS array(vm->m_pStackBase[0]);
    SQObjPtrGS compare(vm->m_pStackBase[1]);
    int size = static_cast<SQArrayGS*>(array.m_Obj.m_pRef)->m_nSize;
    if (size > 1)
    {
        u32 type = compare.m_Obj.m_nType;
        int mode = ((type - 0x08000100) & ~0x100u) == 0 ? 2 : -1;
        if (SQArray_Slice_140b20560(vm, &array.m_Obj, 0, size - 1, mode))
            result = 0;
    }
    else
        result = 0;
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(result));
}

// @decomp va=0x140b38440 symbol=SQVM_PushEntObjNullGS status=cleaned name=sub_140b38440 subsys=particles
extern "C" void SQVM_PushEntObjNullGS(SQVMGS* v, void* pEnt)
{
    SQObjGS* pObj;
    if (pEnt && (pObj = EntGetObj_140b5eb70(pEnt)) != nullptr)
    {
        PushObjValGS(v, SQObjPtrGS(*pObj));
        return;
    }
    PushObjGS(v, g_SQNullObj_142348B20);
}

// @decomp va=0x140b37b00 symbol=SQTable_ClearGS status=cleaned name=sub_140b37b00 subsys=particles
extern "C" void SQTable_ClearGS(SQTableGS* pTab)
{
    s32 i = pTab->m_nIterHead;
    while (i != -1)
    {
        AssignObjGS(pTab->m_pNodes[i].m_Val, g_SQNullObj_142348B20);
        AssignObjGS(pTab->m_pNodes[i].m_Key, g_SQNullObj_142348B20);
        pTab->m_pNodes[i].m_nNext = -1;
        s32 nNext = pTab->m_pNodes[i].m_nIterNext;
        if (nNext == i)
            break;
        i = nNext;
    }
    pTab->m_nUsedNodes = 0;
    pTab->m_nFirstFree = pTab->m_nNumNodes - 1;
    pTab->m_nIterHead = -1;
    pTab->m_nIterTail = -1;
}

// @decomp va=0x140b1eb10 symbol=SQVM_SetSlotGS status=cleaned name=sub_140b1eb10 subsys=particles
extern "C" s32 SQVM_SetSlotGS(SQVMGS* v)
{
    SQObjPtrGS obj(v->m_pStackBase[1]);
    if (obj.m_Obj.m_nType != 0x8001000u)
        return sq_throwerror_1410651e0(v, g_szExpectClosure_1414D5608);
    SQObjPtrGS val(v->m_pStackBase[2]);
    u8* pTarget = reinterpret_cast<u8*>(obj.m_Obj.m_pRef);
    *reinterpret_cast<s32*>(pTarget + 0x14c) = 1;
    AssignObjGS(*reinterpret_cast<SQObjGS*>(pTarget + 0x150), val.m_Obj);
    return 0;
}


// @decomp va=0x140b38340 symbol=SQVM_PushEntObjGS status=cleaned name=sub_140b38340 subsys=particles
extern "C" void SQVM_PushEntObjGS(SQVMGS* v, void* pEnt)
{
    if (pEnt)
    {
        PushObjValGS(v, SQObjPtrGS(*EntGetObj_140b5eb70(pEnt)));
        return;
    }
    PushObjGS(v, g_SQNullObj_142348B20);
}


static __forceinline u64 HashObjGS(const SQObjGS& key)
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
        return reinterpret_cast<SQStringGS*>(key.m_pRef)->m_nHash;
    default:
        return (static_cast<s64>(key.m_uVal) >> 3) ^ static_cast<s64>(static_cast<s32>(key.m_nPad04));
    }
}



// @decomp va=0x140b25430 symbol=SQVM_SetFlagObjGS status=cleaned name=sub_140b25430 subsys=particles
extern "C" void SQVM_SetFlagObjGS(u8* pSelf, SQVMGS* v, const SQObjGS* pObj)
{
    PushObjValGS(v, SQObjPtrGS(*pObj));
    sq_poptop_1410617d0(v);
    if (pObj->m_nType & 0x8000000u)
        SQTable_DelRef_140b34440(v->m_pSS + 0x4050, const_cast<SQObjGS*>(pObj));
    u8* pSub = *reinterpret_cast<u8**>(pSelf + 0xa10);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(pSub + 0x68)) = 1;
    pSub = *reinterpret_cast<u8**>(pSelf + 0xa10);
    *reinterpret_cast<u8*>(*reinterpret_cast<u8**>(pSub + 0x70)) = 1;
}


// @decomp va=0x140b2f540 symbol=SQObjBlock7_DtorGS status=cleaned name=sub_140b2f540 subsys=particles
static __forceinline void ReleaseObjGS(SQObjGS& o)
{
    if (o.m_nType & 0x8000000u)
    {
        if (--o.m_pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS*)>(o.m_pRef->vtable[1])(o.m_pRef);
    }
}

extern "C" void SQObjBlock7_DtorGS(SQObjGS* pArr)
{
    ReleaseObjGS(pArr[6]);
    ReleaseObjGS(pArr[5]);
    ReleaseObjGS(pArr[4]);
    ReleaseObjGS(pArr[3]);
    ReleaseObjGS(pArr[2]);
    ReleaseObjGS(pArr[1]);
    ReleaseObjGS(pArr[0]);
}


// @decomp va=0x140b241f0 symbol=SQVec_ResizeGS status=cleaned name=sub_140b241f0 subsys=particles
extern "C" void SQVec_ResizeGS(SQVecGS* pVec, u32 nNewSize, const SQObjGS& fill)
{
    if (nNewSize > pVec->m_nAlloc)
    {
        u32 nAlloc = nNewSize ? nNewSize : 4u;
        pVec->m_pVals = SQVec_Realloc_14108d990(pVec->m_pVals, pVec->m_nAlloc * 16u, nAlloc * 16u, pVec->m_nBucket);
        pVec->m_nAlloc = nAlloc;
    }
    if (nNewSize > pVec->m_nSize)
    {
        do
        {
            SQObjGS* pDst = &pVec->m_pVals[pVec->m_nSize];
            *pDst = fill;
            if (pDst->m_nType & 0x8000000u)
                ++pDst->m_pRef->m_nRefCount;
            ++pVec->m_nSize;
        } while (pVec->m_nSize < nNewSize);
    }
    else
    {
        for (u32 i = nNewSize; i < pVec->m_nSize; ++i)
        {
            SQObjGS* pDst = &pVec->m_pVals[i];
            if (pDst->m_nType & 0x8000000u)
            {
                if (--pDst->m_pRef->m_nRefCount == 0)
                    reinterpret_cast<void(*)(SQRefObjGS*)>(pDst->m_pRef->vtable[1])(pDst->m_pRef);
            }
        }
        pVec->m_nSize = nNewSize;
    }
}




// @decomp va=0x140b1f7f0 symbol=SQVM_ToCharGS status=cleaned name=sub_140b1f7f0 subsys=particles
extern "C" s32 SQVM_ToCharGS(SQVMGS* v)
{
    SQObjGS* pArg = v->m_pStackBase;
    char ch = (pArg->m_nType == 0x5000004u) ? static_cast<char>(static_cast<s32>(pArg->m_flVal)) : static_cast<char>(pArg->m_nInt);
    u8* pSS = v->m_pSS;
    SQStringGS* pStr = SQStr_Create_140b34c60(*reinterpret_cast<void**>(pSS + 0x4048), &ch, 1);
    pStr->m_pSS = pSS;
    SQObjGS o;
    o.m_nType = 0x8000010u;
    o.m_nPad04 = 0;
    o.m_pRef = pStr;
    PushObjValGS(v, SQObjPtrGS(o));
    return 1;
}


// @decomp va=0x140b24120 symbol=sq_getweakrefvalGS status=cleaned name=sq_getweakrefval subsys=particles
extern "C" s32 sq_getweakrefvalGS(SQVMGS* v)
{
    SQObjGS* pArg = v->m_pStackBase;
    if (pArg->m_nType != 0x8010000u)
    {
        if (sq_throwerror_1410651e0(v, g_szExpectWeak_1415b6138) < 0)
            return -1;
    }
    else
    {
        SQWeakRefGS* pWeak = reinterpret_cast<SQWeakRefGS*>(pArg->m_pRef);
        PushObjValGS(v, SQObjPtrGS(pWeak->m_Obj));
    }
    return 1;
}

// @decomp va=0x140b37c00 symbol=SQTable_FinalizeGS status=cleaned name=SQTable::Finalize subsys=particles
extern "C" void SQTable_FinalizeGS(SQRefHolderGS* pTab)
{
    SQTable_Clear_140b37b00(reinterpret_cast<SQTableGS*>(pTab));
    if (pTab)
    {
        if (pTab->m_pObj)
        {
            if (--pTab->m_pObj->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS*)>(pTab->m_pObj->vtable[1])(pTab->m_pObj);
            pTab->m_pObj = nullptr;
        }
        pTab->m_pObj = nullptr;
    }
}
} // namespace detail_particles_gold_sq

// --- particles_gold_sq2 ---
namespace detail_particles_gold_sq2
{
// Core Squirrel VM containers, table/array/string methods, and destructors.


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
extern const SQObjGS2 g_SQNullObj_142348B20;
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
} // namespace detail_particles_gold_sq2

// --- particles_gold_sq3 ---
namespace detail_particles_gold_sq3
{
// Core Squirrel VM value conversion, string slicing, array construction, and destructors.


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
extern const char g_szTypeFmt_1415B5D40[];
extern const char g_szTypeStr_1413533EC[];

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
        SQVM_RaiseFmt_1410833a0(v, g_szTypeFmt_1415B5D40, g_szTypeStr_1413533EC, reinterpret_cast<SQStringGS3*>(tmp.m_Obj.m_pRef)->m_szData);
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
} // namespace detail_particles_gold_sq3

// --- particles_gold_sq4 ---
namespace detail_particles_gold_sq4
{
// Squirrel GC mark routines, table deletion, thread call wrappers, and vector helpers.


struct IMemAllocGS4
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct SQRefObjGS4
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjGS4
{
    s32 m_nType;       // +0x00
    u32 m_nPad04;      // +0x04
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjGS4* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQStringGS4 : public SQRefObjGS4
{
    u8 _pad10[0x18];
    void* m_pSS;       // +0x28
    u32 m_nLen;        // +0x30
    u32 _pad34;
    u64 m_nHash;       // +0x38
    char m_szData[1];  // +0x40
};

struct SQCollectableGS4
{
    void** vtable;              // +0x00
    u32 m_nRefCount;            // +0x08
    u32 _pad0c;
    u8 _pad10[0x18];
    SQCollectableGS4* m_pNext;  // +0x28
    SQCollectableGS4* m_pPrev;  // +0x30
    u8* m_pSS;                  // +0x38
}; // size 0x40

struct SQVec4GS4
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    void* m_pVals;     // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQVec16GS4
{
    s32 m_nBucket;     // +0x00
    u32 _pad04;
    SQObjGS4* m_pVals; // +0x08
    u32 m_nSize;       // +0x10
    u32 m_nAlloc;      // +0x14
};

struct SQLocalVarInfoGS4
{
    u8 _pad00[0x18];
    SQObjGS4 m_Name;   // +0x18
    u8 _pad28[0x08];
}; // size 0x30

struct SQFuncProtoGS4 : public SQCollectableGS4
{
    u8 _pad40[0x68];
    s32 m_nLiterals;              // +0xa8
    u32 _padac;
    SQObjGS4* m_pLiterals;        // +0xb0
    u8 _padb8[0x10];
    s32 m_nParams;                // +0xc8
    u32 _padcc;
    SQObjGS4* m_pParams;          // +0xd0
    u8 _padd8[0x10];
    s32 m_nLocals;                // +0xe8
    u32 _padec;
    SQLocalVarInfoGS4* m_pLocals; // +0xf0
    s32 m_nOuter;                 // +0xf8
    u32 _padfc;
    SQObjGS4* m_pOuter;           // +0x100
};

struct SQClassGS4 : public SQCollectableGS4
{
    u8 _pad40[0x20];
    u32 m_nNumMembers; // +0x60
};

struct SQInstanceGS4 : public SQCollectableGS4
{
    u8 _pad40[0x08];
    SQClassGS4* m_pClass; // +0x48
    u8 _pad50[0x18];
    SQObjGS4 m_Vals[1];   // +0x68
};

struct SQArrayGS4 : public SQCollectableGS4
{
    SQVec16GS4 m_Vec;     // +0x40
};

struct SQStructInstGS4 : public SQCollectableGS4
{
    s32 m_nCount;         // +0x40
    u32 _pad44;
    SQObjGS4 m_Vals[1];   // +0x48
};

struct SQNativeClosureGS4 : public SQCollectableGS4
{
    u8 _pad40[0x20];
    SQVec16GS4 m_Vec60;   // +0x60
};

struct SQTableNodeGS4
{
    SQObjGS4 m_Val;    // +0x00
    SQObjGS4 m_Key;    // +0x10
    s32 m_nNext;       // +0x20
    u16 m_nIterNext;   // +0x24
    u16 m_nIterPrev;   // +0x26
}; // size 0x28

struct SQTableGS4 : public SQCollectableGS4
{
    u8 _pad40[0x08];
    SQTableNodeGS4* m_pNodes; // +0x48
    s32 m_nNumNodes;          // +0x50
    s32 m_nUsedNodes;         // +0x54
    s32 m_nFirstFree;         // +0x58
    s32 m_nIterHead;          // +0x5c
    s32 m_nIterTail;          // +0x60
};

struct SQSharedStateGS4
{
    u8 _pad00[0x4388];
    void (*m_pPrintFunc)(void*, const char*, ...); // +0x4388
};

struct SQVMGS4 : public SQRefObjGS4
{
    u8 _pad10[0x44];
    u32 m_nStackBaseIdx;       // +0x54
    SQObjGS4* m_pStackBase;    // +0x58
    SQSharedStateGS4* m_pSS;   // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;                // +0x78
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjGS4* m_pStack;        // +0x88
    u8 _pad90[0x50];
    SQObjGS4 m_RootTable;      // +0xe0
    SQObjGS4 m_LastError;      // +0xf0
    u8 _pad100[0x3c];
    s32 m_nCallErr;            // +0x13c
};

struct SQObjPtrGS4
{
    SQObjGS4 m_Obj;

    __forceinline SQObjPtrGS4() {}
    __forceinline SQObjPtrGS4(const SQObjGS4& o)
    {
        m_Obj = o;
        if (m_Obj.m_nType & 0x8000000u)
            ++m_Obj.m_pRef->m_nRefCount;
    }
    __forceinline ~SQObjPtrGS4()
    {
        if (m_Obj.m_nType & 0x8000000u)
        {
            if (--m_Obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjGS4*)>(m_Obj.m_pRef->vtable[1])(m_Obj.m_pRef);
        }
    }
};

struct CStdStringGS4
{
    union {
        char buf[16];
        const char* ptr;
    } u;              // +0x00
    size_t len;       // +0x10
    size_t cap;       // +0x18
};

struct CMsgStructGS4
{
    u32 f00;          // +0x00
    u32 _pad04;
    CStdStringGS4 s;  // +0x08
    u32 f28;          // +0x28
    u32 _pad2c;
    u8 b30[0x10];     // +0x30
    u32 f40;          // +0x40
    u32 _pad44;
    u8 b48[0x10];     // +0x48
};

extern "C" {
extern const SQObjGS4 g_SQNullObj_142348B20;
extern IMemAllocGS4* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern const char g_szFmtInfo_141324598[];
extern const char g_szExpectThread_140fd5608[];
extern u32 g_nRingIdx_142981cf0;
extern char g_szRingBuf_142a303df0[][0x100];
extern u8* g_pSysMgr_14234a6c8;

IMemAllocGS4* CreateGlobalMemAlloc_140462930();
void SQObj_Mark_140b333b0(SQObjGS4* pObj, SQCollectableGS4** ppChain);
void SQTable_Rehash_140b36e70(SQTableGS4* pTab, bool bForce);
s32 SQVM_Call_141065280(SQVMGS4* v, s32 nArgs, s32 bRet, s32 bRaise);
s32 sq_throwerror_1410651e0(SQVMGS4* v, const char* pszMsg);
s32 sq_getstackinfos_14105f950(SQVMGS4* v, s32 nLevel, s32 nFlags, s32* pLine, const char** pFile);
void StdStr_Assign_1401e1300(CStdStringGS4* pDst, const char* pSrc, size_t nLen);
const char* FmtIdx_140b2bd50(s32 nIdx);
void FmtBuf_140b2cda0(void* pSelf, char* pBuf, size_t nLen);
void SpinLockSlow_1404631f0(volatile long* pLock);
void* GetSlotObj_140b1c8a0(void* pMgr, u16 nIdx);
}

static __forceinline void AssignObjGS4(SQObjGS4& dst, const SQObjGS4& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjGS4* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS4*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static __forceinline void NullObjGS4(SQObjGS4& o)
{
    u32 t = o.m_nType;
    o.m_nType = 0x1000001u;
    o.m_nPad04 = 0;
    if (t & 0x8000000u)
    {
        SQRefObjGS4* pRef = o.m_pRef;
        o.m_uVal = 0;
        if (--pRef->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjGS4*)>(pRef->vtable[1])(pRef);
    }
    else
    {
        o.m_uVal = 0;
    }
}

static __forceinline void PushObjGS4(SQVMGS4* v, const SQObjGS4& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjGS4(v->m_pStack[nTop], src);
}

static __forceinline void PopObjGS4(SQVMGS4* v)
{
    NullObjGS4(v->m_pStack[--v->m_nTop]);
}

static __forceinline void MarkObjInlineGS4(SQObjGS4* pObj, SQCollectableGS4** ppChain)
{
    switch (pObj->m_nType)
    {
    case 0x8000040:
    case 0x8000100:
    case 0x8000200:
    case 0x8001000:
    case 0x8002000:
    case 0x8004000:
    case 0x8100000:
    case 0x8200000:
    case 0xa000020:
    case 0xa000080:
    case 0xa008000:
    case 0xa400000:
        reinterpret_cast<void(*)(SQRefObjGS4*, SQCollectableGS4**)>(pObj->m_pRef->vtable[2])(pObj->m_pRef, ppChain);
        break;
    default:
        break;
    }
}

static __forceinline void RemoveFromChainGS4(SQCollectableGS4** ppChain, SQCollectableGS4* t)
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

static __forceinline void AddToChainGS4(SQCollectableGS4** ppChain, SQCollectableGS4* t)
{
    t->m_pPrev = nullptr;
    t->m_pNext = *ppChain;
    if (*ppChain)
        (*ppChain)->m_pPrev = t;
    *ppChain = t;
}

static __forceinline void MoveToMarkChainGS4(SQCollectableGS4* pObj, SQCollectableGS4** ppChain)
{
    RemoveFromChainGS4(reinterpret_cast<SQCollectableGS4**>(pObj->m_pSS + 0x4288), pObj);
    AddToChainGS4(ppChain, pObj);
}

static __forceinline u64 HashObjGS4(const SQObjGS4& key)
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
        return reinterpret_cast<SQStringGS4*>(key.m_pRef)->m_nHash;
    default:
        return (static_cast<s64>(key.m_uVal) >> 3) ^ static_cast<s64>(static_cast<s32>(key.m_nPad04));
    }
}

static __forceinline SQObjGS4* GetStackAddrGS4(SQVMGS4* v, s32 nIdx)
{
    if (nIdx >= 0)
        return &v->m_pStackBase[nIdx - 1];
    return &v->m_pStack[v->m_nTop + nIdx];
}


// @decomp va=0x140b2e2f0 symbol=SQInstance_MarkGS4 status=cleaned name=SQInstance::vfunc_2 subsys=particles
extern "C" void SQInstance_MarkGS4(SQInstanceGS4* pObj, SQCollectableGS4** ppChain)
{
    if (pObj->m_nRefCount & 0x80000000u)
        return;
    pObj->m_nRefCount |= 0x80000000u;
    reinterpret_cast<void(*)(SQClassGS4*, SQCollectableGS4**)>(pObj->m_pClass->vtable[2])(pObj->m_pClass, ppChain);
    u32 nCount = pObj->m_pClass->m_nNumMembers;
    for (u32 i = 0; i < nCount; ++i)
        SQObj_Mark_140b333b0(&pObj->m_Vals[i], ppChain);
    MoveToMarkChainGS4(pObj, ppChain);
}



// @decomp va=0x140b2e940 symbol=SQStructInst_MarkGS4 status=cleaned name=SQStructInstance::vfunc_2 subsys=particles
extern "C" void SQStructInst_MarkGS4(SQStructInstGS4* pObj, SQCollectableGS4** ppChain)
{
    if (pObj->m_nRefCount & 0x80000000u)
        return;
    pObj->m_nRefCount |= 0x80000000u;
    for (s32 i = 0; i < pObj->m_nCount; ++i)
        SQObj_Mark_140b333b0(&pObj->m_Vals[i], ppChain);
    MoveToMarkChainGS4(pObj, ppChain);
}

// @decomp va=0x140b2e480 symbol=SQNativeClosure_MarkGS4 status=cleaned name=SQNativeClosure::vfunc_2 subsys=particles
extern "C" void SQNativeClosure_MarkGS4(SQNativeClosureGS4* pObj, SQCollectableGS4** ppChain)
{
    if (pObj->m_nRefCount & 0x80000000u)
        return;
    pObj->m_nRefCount |= 0x80000000u;
    for (u32 i = 0; i < pObj->m_Vec60.m_nSize; ++i)
        SQObj_Mark_140b333b0(&pObj->m_Vec60.m_pVals[i], ppChain);
    MoveToMarkChainGS4(pObj, ppChain);
}
} // namespace detail_particles_gold_sq4
