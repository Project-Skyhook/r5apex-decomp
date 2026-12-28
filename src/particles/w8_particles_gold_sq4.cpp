// Squirrel GC mark routines, table deletion, thread call wrappers, and vector helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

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
extern const SQObjGS4 g_SQNullObj_141948b18;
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













