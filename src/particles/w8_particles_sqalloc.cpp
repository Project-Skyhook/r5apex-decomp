// Squirrel VM heap object allocators, table node pools, and string helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct IMemAllocSQ
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

struct SQRefObjSQ
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    s32 _pad0c;
};

struct SQObjSQ
{
    u64 m_nType;       // +0x00
    union {
        u64 m_uVal;
        SQRefObjSQ* m_pRef;
    };                 // +0x08
}; // size 0x10

struct SQCollectableSQ
{
    void* m_pVtbl;              // +0x00
    u32 m_nRefCount;            // +0x08
    s32 _pad0c;
    void* m_pWeakRef;           // +0x10
    s32 m_nBucket;              // +0x18
    s32 _pad1c;
    u64 _pad20;
    SQCollectableSQ* m_pNext;   // +0x28
    SQCollectableSQ* m_pPrev;   // +0x30
    struct SQSharedStateSQ* m_pSS; // +0x38
}; // size 0x40

struct SQSharedStateSQ
{
    u8 _pad00[0x4010];
    void* m_pRoot4010;          // +0x4010
    u8 _pad4018[0x270];
    SQCollectableSQ* m_pGCChain; // +0x4288
    u8 _pad4290[0x1a0];
    s32 m_nBucket;              // +0x4430
};

struct SQClosureObjSQ : public SQCollectableSQ
{
    u8 m_b40;          // +0x40
    u8 _pad41[7];
    s32 m_n48;         // +0x48
    s32 _pad4c;
    u64 m_q50;         // +0x50
    u64 m_q58;         // +0x58
    s32 m_n60;         // +0x60
    s32 _pad64;
    u64 m_q68;         // +0x68
    u64 m_q70;         // +0x70
    void* m_p78;       // +0x78
    SQObjSQ m_Obj80;   // +0x80
    void* m_p90;       // +0x90
    u64 m_q98;         // +0x98
}; // size 0xa0

struct SQVarObjSQ : public SQCollectableSQ
{
    s32 m_nCount;      // +0x40
    s32 _pad44;
    SQObjSQ m_Arr[1];  // +0x48
};

struct SQNode40SQ
{
    SQObjSQ m_Val;     // +0x00
    SQObjSQ m_Key;     // +0x10
    s32 m_nNext;       // +0x20
    s32 _pad24;
}; // size 0x28

struct SQTableSQ : public SQCollectableSQ
{
    void* m_p40;       // +0x40
    SQNode40SQ* m_pNodes; // +0x48
    s32 m_nNumNodes;   // +0x50
    s32 m_n54;         // +0x54
    s32 m_nFirstFree;  // +0x58
    s32 m_n5C;         // +0x5c
    s32 m_n60;         // +0x60
    s32 _pad64;
}; // size 0x68

struct SQArraySQ : public SQCollectableSQ
{
    u8 m_Vec40[0x18];  // +0x40
}; // size 0x58

struct SQOuterSQ : public SQCollectableSQ
{
    SQObjSQ m_Obj40;   // +0x40
    SQObjSQ m_Obj50;   // +0x50
    s32 m_n60;         // +0x60
    s32 _pad64;
    u64 m_q68;         // +0x68
    u64 m_q70;         // +0x70
}; // size 0x78

struct SQPoolItemSQ
{
    u64 m_q0;          // +0x00
    u64 m_q8;          // +0x08
    s32 m_n10;         // +0x10
    s32 _pad14;
    SQPoolItemSQ* m_pNext; // +0x18
}; // size 0x20

struct SQPoolSQ
{
    s32 m_nCap;        // +0x00
    s32 m_n4;          // +0x04
    SQPoolItemSQ* m_pHead; // +0x08
    SQPoolItemSQ* m_pBase; // +0x10
    void** m_pPtrs;    // +0x18
    s32 m_nBucket;     // +0x20
};

struct SQWeakRefTargetSQ
{
    void* m_pVtbl;     // +0x00
    s32 m_nRefCount;   // +0x08
    s32 _pad0c;
    struct SQWeakRefObjSQ* m_pWeak; // +0x10
    s32 m_nBucket;     // +0x18
};

struct SQWeakRefObjSQ
{
    void* m_pVtbl;     // +0x00
    s32 m_nRefCount;   // +0x08
    s32 _pad0c;
    void* m_pWeak;     // +0x10
    s32 m_nBucket;     // +0x18
    u8 _pad1c[0x0c];
    s32 m_n28;         // +0x28
    s32 m_n2C;         // +0x2c
    SQWeakRefTargetSQ* m_pOwner; // +0x30
}; // size 0x38

struct SQHashTableSQ
{
    void* m_pBuckets;  // +0x00
    s32 m_nSizeIdx;    // +0x08
    s32 m_nCap;        // +0x0c
    s32 _pad10;
    s32 m_nBucket;     // +0x14
};

struct SQStrPoolSQ
{
    const char* m_pszPrefix; // +0x00
    s64 m_nPrefixLen;        // +0x08
    u8 m_Set10[1];           // +0x10
};

#pragma pack(push, 4)
struct CObjF69SQ
{
    s32 m_n0;
    u8 m_b4;
    u8 m_b5;
    u8 m_b6;
    u8 _pad7[5];
    u64 m_qC;
    u32 _pad14;
    void* m_p18;
    s32 m_n20;
    u8 _pad24[0x18];
    u64 m_q3C;
    u64 m_q44;
    u64 m_q4C;
};
#pragma pack(pop)

struct CObjF6e3SQ
{
    void* m_pVtbl;     // +0x00
    u8 _pad08[0x08];
    s32 m_n10;         // +0x10
    u8 _pad14[0x2e7c];
    s32 m_n2E90;       // +0x2e90
    s32 _pad2e94;
    u64 m_q2E98;       // +0x2e98
    u64 m_q2EA0;       // +0x2ea0
    u64 m_q2EA8;       // +0x2ea8
};

extern "C" {
extern IMemAllocSQ* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern void* g_vtableB2eb_1414d6160;
extern void* g_vtableB364_1414d61b8;
extern void* g_vtableB2d6_1414d5fa0;
extern void* g_vtableB2b9_1414d5fb8;
extern void* g_vtableB1d4_1414d5b90;
extern void* g_vtableB1d3_1414d6248;
extern void* g_vtableF6e3_14159c368;
extern const s32 g_nPrimeSizes_14131ae08[];

IMemAllocSQ* CreateGlobalMemAlloc_140462930();
void* memset_14119ffd0(void* pDst, s32 nVal, size_t nBytes);
void SQArrayVecInit_140b241f0(void* pVec, s32 nSize, const SQObjSQ* pDef);
void SQStrSetInsert_1401b4aa0(void* pSet, char** ppStr);
void F6e3BaseCtor_140f5be10(CObjF6e3SQ* pSelf, s32 n1, s32 n2);
}

static __forceinline IMemAllocSQ* GetAllocSQ()
{
    IMemAllocSQ* a = g_pMemAlloc_14d40b538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    return a;
}

static __forceinline void LinkGCSQ(SQSharedStateSQ* pSS, SQCollectableSQ* pObj)
{
    pObj->m_pNext = nullptr;
    pObj->m_pPrev = nullptr;
    pObj->m_pSS = pSS;
    pObj->m_pNext = pSS->m_pGCChain;
    if (pSS->m_pGCChain)
        pSS->m_pGCChain->m_pPrev = pObj;
    pSS->m_pGCChain = pObj;
}


// @decomp va=0x140b364b0 symbol=SQAlloc_B364 status=cleaned name=sub_140b364b0 subsys=particles
extern "C" DECOMP_NOINLINE SQVarObjSQ* SQAlloc_B364(SQSharedStateSQ* pSS, s32 nCount)
{
    u32 nBytes = (nCount + 9) * 16;
    g_nMemByBucket_14d4f3900[pSS->m_nBucket] += nBytes;
    SQVarObjSQ* p = reinterpret_cast<SQVarObjSQ*>(GetAllocSQ()->Alloc(nBytes));
    s32 nBucket = pSS->m_nBucket;
    g_nMemTotal_14d4f38f8 += nBytes;
    p->m_nRefCount = 0;
    p->m_pWeakRef = nullptr;
    p->m_nBucket = nBucket;
    p->m_pVtbl = &g_vtableB364_1414d61b8;
    LinkGCSQ(pSS, p);
    p->m_nCount = nCount;
    for (s32 i = 0; i < nCount; ++i)
    {
        p->m_Arr[i].m_nType = 0x1000001;
        p->m_Arr[i].m_uVal = 0;
    }
    return p;
}





static __forceinline void OpDeleteSQ(void* p)
{
    if (p)
        GetAllocSQ()->Free(p);
}




// @decomp va=0x140b1d370 symbol=SQTable_AllocB1d3 status=cleaned name=sub_140b1d370 subsys=particles
extern "C" void SQTable_AllocNodesB36d(SQTableSQ* pTbl, s32 nNodes);

extern "C" DECOMP_NOINLINE SQTableSQ* SQTable_AllocB1d3(SQSharedStateSQ* pSS, s32 nInitial, s32 nBucket)
{
    g_nMemByBucket_14d4f3900[nBucket] += 0x68;
    SQTableSQ* p = reinterpret_cast<SQTableSQ*>(GetAllocSQ()->Alloc(0x68));
    s32 nSSBucket = pSS->m_nBucket;
    g_nMemTotal_14d4f38f8 += 0x68;
    p->m_nRefCount = 0;
    p->m_pWeakRef = nullptr;
    p->m_nBucket = nSSBucket;
    p->m_pVtbl = &g_vtableB1d3_1414d6248;
    s32 nCap = 4;
    while (nInitial > nCap)
        nCap *= 2;
    SQTable_AllocNodesB36d(p, nCap);
    p->m_n54 = 0;
    p->m_p40 = nullptr;
    LinkGCSQ(pSS, p);
    p->m_p40 = nullptr;
    p->m_n5C = -1;
    p->m_n60 = -1;
    return p;
}


// @decomp va=0x140f6e3f0 symbol=ObjF6e3_Create status=cleaned name=sub_140f6e3f0 subsys=particles
extern "C" DECOMP_NOINLINE CObjF6e3SQ* ObjF6e3_Create()
{
    CObjF6e3SQ* p = reinterpret_cast<CObjF6e3SQ*>(GetAllocSQ()->Alloc(0x4180));
    if (p)
    {
        F6e3BaseCtor_140f5be10(p, 0, 0);
        p->m_q2EA0 = 1;
        p->m_n2E90 = 0;
        p->m_q2E98 = 0;
        p->m_q2EA8 = 0;
        p->m_pVtbl = &g_vtableF6e3_14159c368;
        p->m_n10 = 10;
        return p;
    }
    return nullptr;
}
