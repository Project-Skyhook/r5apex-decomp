// CUtlMemory/CUtlVector purge, destructor, allocator, and factory helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct IMemAllocP1
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

struct CHashSubP1
{
    void* m_pData;     // +0x00
    u8* m_pBuckets;    // +0x08
    void* m_pLinks;    // +0x10
    s32 m_nCap;        // +0x18
    s32 m_nBuckets;    // +0x1c
    s32 m_nCount;      // +0x20
    s32 m_n24;         // +0x24
}; // size 0x28

struct CHashVecP1
{
    void* m_pData;     // +0x00
    s32 m_nCap;        // +0x08
    s32 m_nCount;      // +0x0c
}; // size 0x10

struct CHashTableP1
{
    u8 _pad00[0x48];
    CHashSubP1* m_pSub48; // +0x48
    CHashSubP1* m_pSub50; // +0x50
    CHashVecP1* m_pVec58; // +0x58
};

struct CObjF6eNode
{
    u64 m_q0;
    u64 m_q8;
    u64 m_q10;
    u32 m_n18;
    u32 _pad1c;
}; // size 0x20

struct CObjF6eRoot
{
    s32 m_n0;
    s32 _pad4;
    CObjF6eNode* m_p8;
    CObjF6eNode* m_p10;
    CObjF6eNode* m_p18;
}; // size 0x20

struct CObjF4e
{
    void* m_p00;
    void* m_p08;
};

struct CObjB0c2
{
    u8 _pad00[0x10];
    void* m_p10;
    void* m_p18;
};

struct CObjBcf9
{
    void* m_pVtbl;     // +0x00
    void* m_pMem;      // +0x08
    s64 m_nAlloc;      // +0x10
    s64 m_nGrow;       // +0x18
    s32 m_nSize;       // +0x20
    s32 _pad24;
    void* m_pFn28;     // +0x28
    void* m_pFn30;     // +0x30
    u8 m_b38;          // +0x38
    u8 _pad39[3];
    s32 m_n3C;         // +0x3c
}; // size 0x40

struct CObjF63Node
{
    void** m_pVtbl;    // +0x00
    void* m_pOwner;    // +0x08
    u64 m_q10;
    u64 m_q18;
    u64 m_q20;
    u32 m_n28;
    u32 _pad2c;
}; // size 0x30

extern "C" {
extern IMemAllocP1* g_pMemAlloc_14d40b538;
extern void* g_vtableBbe1_1414da8a8;
extern void* g_vtableBbe2_1414d92f8;
extern void* g_vtableBc1e_1414db6e8;
extern void* g_vtableBc19_1414d80e8;
extern u8* g_pSingleBc19_14d4e6f28;
extern void* g_vtableBcf9_1_1414eaa40;
extern void* g_vtableBcf9_2_1414efa28;
extern void* g_vtableBcf9_3_1414f0428;
extern void* g_fnBcf9_A_1408eb4c0;
extern void* g_fnBcf9_B_1408eb4b0;
extern CObjBcf9* g_pBcf9_1_14238dc90;
extern CObjBcf9* g_pBcf9_2_14238dc98;
extern CObjBcf9* g_pBcf9_3_14238dca0;
extern void* g_pEngineBc0f_14d4ec360;
extern void* g_pGlobalBc0f_14d40b328;
extern void* g_vtableF63_14159c5f0;
extern CObjF63Node** g_pVecF63Mem_165db2540;
extern s64 g_nVecF63Alloc_165db2548;
extern s64 g_nVecF63Grow_165db2550;
extern s32 g_nVecF63Size_165db2558;

IMemAllocP1* CreateGlobalMemAlloc_140462930();
void* memset_14119ffd0(void* pDst, s32 nVal, size_t nBytes);
void HashSubDtor_140f451f0(CHashSubP1* pSub);
void HashVecDtor_140f452a0(CHashVecP1* pVec);
CHashSubP1* HashSubCtor_140f4d5a0(CHashSubP1* pSub, s32 nCap, s32 nBuckets);
void BbeBase1_1408394a0(u8* pSelf);
void BbeBase2_140bbf470(u8* pSelf);
void BbeSub1_14047bee0(u8* pSub);
void BbeSub2_1404810a0(u8* pSub);
u8* Bc1eCtor_140b69700(u8* pSelf);
bool EntInit_140ce4cd0(u8* pSelf, void* pArg);
void Bc1eDtor_140cc5120(u8* pSelf);
void Bc19Ctor_140ce3770(u8* pSelf, s32 nFlag);
void UTIL_Remove_140e37010(u8* pEnt);
void Bc19Dtor_140ce49c0(u8* pSelf);
void Bcf9VecInit_1401d1990(void* pVec);
void Bcf9VecSetSize_1401d1be0(void* pVec, s32 nCur, s32 nAdd);
void Bc0fBuild_14033d8b0(u8* pCtx, s32 n1, void* pArg, void* pGlob);
s32 Bc0fExec_14033dbc0(u8* pCtx, void* pArg);
void Bc0fCleanup_14033f180(s32 n1, void* p2);
void* ReallocF63_140461330(void* pMem, size_t nBytes);
}

static __forceinline IMemAllocP1* GetAllocP1()
{
    IMemAllocP1* a = g_pMemAlloc_14d40b538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    return a;
}

static __forceinline void PurgeMemP1(void** ppMem, s64* pAllocCnt, s64 nGrowSize)
{
    if (nGrowSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            IMemAllocP1* a = g_pMemAlloc_14d40b538;
            if (!a)
            {
                a = CreateGlobalMemAlloc_140462930();
                p = *ppMem;
                g_pMemAlloc_14d40b538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

// @decomp va=0x140afcc90 symbol=ObjAfcc_Purge4 status=cleaned name=sub_140afcc90 subsys=particles
extern "C" DECOMP_NOINLINE void ObjAfcc_Purge4(u8* pSelf)
{
    *reinterpret_cast<s64*>(pSelf + 0x80) = 0;
    PurgeMemP1(reinterpret_cast<void**>(pSelf + 0x68), reinterpret_cast<s64*>(pSelf + 0x70), *reinterpret_cast<s64*>(pSelf + 0x78));
    *reinterpret_cast<s64*>(pSelf + 0x60) = 0;
    PurgeMemP1(reinterpret_cast<void**>(pSelf + 0x48), reinterpret_cast<s64*>(pSelf + 0x50), *reinterpret_cast<s64*>(pSelf + 0x58));
    *reinterpret_cast<s64*>(pSelf + 0x40) = 0;
    PurgeMemP1(reinterpret_cast<void**>(pSelf + 0x28), reinterpret_cast<s64*>(pSelf + 0x30), *reinterpret_cast<s64*>(pSelf + 0x38));
    *reinterpret_cast<s64*>(pSelf + 0x20) = 0;
    PurgeMemP1(reinterpret_cast<void**>(pSelf + 0x08), reinterpret_cast<s64*>(pSelf + 0x10), *reinterpret_cast<s64*>(pSelf + 0x18));
}


static __forceinline void OpDeleteP1(void* p)
{
    if (p)
        GetAllocP1()->Free(p);
}

// @decomp va=0x140b0c2f0 symbol=ObjB0c2_Free2 status=cleaned name=sub_140b0c2f0 subsys=particles
extern "C" DECOMP_NOINLINE void ObjB0c2_Free2(CObjB0c2* pSelf)
{
    OpDeleteP1(pSelf->m_p10);
    OpDeleteP1(pSelf->m_p18);
}

// @decomp va=0x140f4e570 symbol=ObjF4e_Alloc2 status=cleaned name=sub_140f4e570 subsys=particles
extern "C" DECOMP_NOINLINE void ObjF4e_Alloc2(CObjF4e* pSelf, s32 nA, s32 nB)
{
    pSelf->m_p00 = GetAllocP1()->Alloc(static_cast<s64>(nA * 12));
    pSelf->m_p08 = GetAllocP1()->Alloc(static_cast<s64>(nB * 32));
}

// @decomp va=0x140f450f0 symbol=HashTableP1_Dtor status=cleaned name=sub_140f450f0 subsys=particles
extern "C" DECOMP_NOINLINE void HashTableP1_Dtor(CHashTableP1* pSelf)
{
    if (pSelf->m_pSub48)
        HashSubDtor_140f451f0(pSelf->m_pSub48);
    if (pSelf->m_pSub50)
        HashSubDtor_140f451f0(pSelf->m_pSub50);
    if (pSelf->m_pVec58)
        OpDeleteP1(pSelf->m_pVec58->m_pData);
    OpDeleteP1(pSelf->m_pSub48);
    OpDeleteP1(pSelf->m_pSub50);
    OpDeleteP1(pSelf->m_pVec58);
}



// @decomp va=0x140f6e720 symbol=ObjF6e_Create status=cleaned name=sub_140f6e720 subsys=particles
extern "C" DECOMP_NOINLINE CObjF6eRoot* ObjF6e_Create()
{
    CObjF6eRoot* pRoot = reinterpret_cast<CObjF6eRoot*>(GetAllocP1()->Alloc(sizeof(CObjF6eRoot)));
    CObjF6eNode* pA = reinterpret_cast<CObjF6eNode*>(GetAllocP1()->Alloc(sizeof(CObjF6eNode)));
    if (pA)
    {
        pA->m_q0 = 0;
        pA->m_q8 = 0;
        pA->m_q10 = 0;
        pA->m_n18 = 0;
    }
    else
    {
        pA = nullptr;
    }
    pRoot->m_p10 = pA;
    CObjF6eNode* pB = reinterpret_cast<CObjF6eNode*>(GetAllocP1()->Alloc(sizeof(CObjF6eNode)));
    if (pB)
    {
        pB->m_q0 = 0;
        pB->m_q8 = 0;
        pB->m_q10 = 0;
        pB->m_n18 = 0;
    }
    else
    {
        pB = nullptr;
    }
    pRoot->m_p18 = pB;
    pRoot->m_p8 = pRoot->m_p10;
    pRoot->m_n0 = 0;
    return pRoot;
}




