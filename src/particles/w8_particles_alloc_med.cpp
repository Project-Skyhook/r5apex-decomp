// Allocator, container, Squirrel string release, and entity destructor helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct IMemAllocAM
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct EntHandleEntryAM
{
    void* m_pEntity;
    s32 m_nSerial;
    s32 _pad0c;
    void* _pPrev;
    void* _pNext;
    u8 _pad20[0x10];
}; // size 0x30

struct TreeNodeAM
{
    TreeNodeAM* m_pLeft;   // +0x00
    TreeNodeAM* m_pParent; // +0x08
    TreeNodeAM* m_pRight;  // +0x10
    u8 m_cColor;           // +0x18
    u8 m_bIsNil;           // +0x19
    u8 _pad1a[6];
    u64 m_Key;             // +0x20
    void* m_pVal;          // +0x28
};

struct TreeHeadAM
{
    TreeNodeAM* m_pMyHead; // +0x00
};

struct MapValAM
{
    u32 m_nVal;
    u8 m_bFlag;
};

struct KeyValPairAM
{
    u64 m_Key;
    MapValAM* m_pVal;
};

struct SQStrBucketAM
{
    void* m_pObj;   // +0x00
    u64 _pad08;     // +0x08
    s32 m_nNext;    // +0x10
    s32 m_nChain;   // +0x14
}; // size 0x18

struct SQStringTableAM
{
    SQStrBucketAM* m_pBuckets; // +0x00
    u32 _pad08;
    s32 m_nNumBuckets;         // +0x0c
    s32 m_nCount;              // +0x10
    s32 m_nBucket;             // +0x14
};

struct SQSharedStateStrAM
{
    u8 _pad00[0x4048];
    SQStringTableAM* m_pStrTable; // +0x4048
};

struct SQStringObjAM
{
    void** vtable;             // +0x00
    u8 _pad08[0x20];
    SQSharedStateStrAM* m_pSS; // +0x28
    u32 m_nLen;                // +0x30
    u32 _pad34;
    u64 m_nHash;               // +0x38
};

struct UtlVecInnerAM
{
    u8 _pad00[0x18];
    void* m_pMem;       // +0x18
    s64 m_nAlloc;       // +0x20
    s64 m_nGrow;        // +0x28
    s32 m_nSize;        // +0x30
    s32 _pad34;
}; // size 0x38

struct UtlVecOuterAM
{
    UtlVecInnerAM* m_pMem; // +0x00
    s64 m_nAlloc;          // +0x08
    s64 m_nGrow;           // +0x10
    s32 m_nSize;           // +0x18
};

struct UtlVec32AM
{
    u8* m_pMem;            // +0x00
    s64 m_nAlloc;          // +0x08
    s64 m_nGrow;           // +0x10
    s32 m_nSize;           // +0x18
};

struct GlobalListElem24AM
{
    u16 m_nPrev;           // +0x00
    u16 m_nNext;           // +0x02
    u8 _pad04[0x14];
}; // size 0x18

struct GlobalListElem56AM
{
    u16 m_nPrev;           // +0x00
    u16 m_nNext;           // +0x02
    u8 _pad04[0x0c];
    u8 m_Obj[0x28];        // +0x10
}; // size 0x38

struct GlobalList24AM
{
    GlobalListElem24AM* m_pMem; // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_nGrow;                // +0x10
    u16 m_nHead;                // +0x18
    u16 m_nTail;                // +0x1a
    u16 m_nFirstFree;           // +0x1c
    u16 m_nMax;                 // +0x1e
    u16 m_nCount;               // +0x20
};

struct GlobalList56AM
{
    GlobalListElem56AM* m_pMem; // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_nGrow;                // +0x10
    u16 m_nHead;                // +0x18
    u16 m_nTail;                // +0x1a
    u16 m_nFirstFree;           // +0x1c
    u16 m_nMax;                 // +0x1e
    u16 m_nCount;               // +0x20
};

struct StringVecAM
{
    char** m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
};

struct EntVecAM
{
    void** m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
};

struct DecoyMgrAM
{
    u8 _pad00[0xb14];
    s32 m_nHead; // +0xb14
};

struct ControlPointAM
{
    u8 _pad00[0x50];
    f32 m_flTime;     // +0x50
    f32 m_flPrevTime; // +0x54
    s32 m_nHash;      // +0x58
    s32 m_nPrevHash;  // +0x5c
    void* m_pCur;     // +0x60
    void* m_pPrev;    // +0x68
}; // size 0x70

struct PartQueryHostAM
{
    u8 _pad00[0x1a0];
    void*** m_pQuery;
};

extern "C" {
extern IMemAllocAM* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern EntHandleEntryAM g_EntList_14241f1a8[];
extern StringVecAM g_StrVec_1426289558;
extern EntVecAM g_BullseyeVec_1419a4bb8;
extern EntVecAM g_DecoyVec_1425c4d0c0;
extern DecoyMgrAM* g_pDecoyMgr_14d4ecc58;
extern GlobalList24AM g_List24_142384ba8;
extern GlobalList56AM g_List56_14234c0b8;
extern PartQueryHostAM* g_pPartMgr_14d4e6d68;
extern void* g_vtblListOwner1_14159c2d0;
extern void* g_vtblListOwner2_14159c5d0;
extern void* g_vtblGrenade_1414d93e8;
extern void* g_vtblBullseye1_14159b2e8;
extern void* g_vtblBullseye2_14159c208;
extern void* g_vtblBullseye3_14159b208;
extern void* g_vtblDecoy_1414f2220;

IMemAllocAM* CreateGlobalMemAlloc_140462930();
TreeNodeAM* TreeExtract_140b29d20(void* pTree, TreeNodeAM* pNode);
void StrDtor_1401e12a0(void* pStr);
void OpDel_14117fcf0(void* pPtr, size_t nSize);
void OpDelSized_1401b3280(void* pPtr, size_t nSize);
TreeNodeAM** TreeInsertHint_140b2a620(TreeHeadAM* pTree, TreeNodeAM** ppOut, bool bLeft, KeyValPairAM* pPair, u8 bFlag);
void ListOwner_Unlink_140a816d0(void* pOwner, void* pNode);
s32 StrCmp_140466d30(const char* a, const char* b);
void MemCpy_1411bd6d0(void* dst, const void* src, size_t n);
void StrVec_Grow_1401ee690(StringVecAM* pVec, s32 nNum);
void GrenadeBaseDtor_140faa1a0(void* pSelf);
void BullseyeSubDtor_140d0d0c0(void* pSub);
void BullseyeBaseDtor_140eb8230(void* pSelf);
void DecoyUnreg_140e06b50(s32 nId);
void DecoyBaseDtor_140cc5120(void* pSelf);
GlobalListElem24AM* List24Get_140bca810(void* pUnused, u16 idx);
GlobalListElem56AM* List56Get_140bcaae0(void* pUnused, u16 idx);
void List56ElemDtor_140bc21e0(void* pElem);
}

static __forceinline IMemAllocAM* GetAllocAM()
{
    IMemAllocAM* a = g_pMemAlloc_14d40b538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    return a;
}

static __forceinline void TreeIncAM(TreeNodeAM*& pPtr)
{
    if (pPtr->m_bIsNil)
        return;
    if (!pPtr->m_pRight->m_bIsNil)
    {
        TreeNodeAM* pR = pPtr->m_pRight;
        for (pPtr = pR; !pPtr->m_pLeft->m_bIsNil; pPtr = pPtr->m_pLeft)
            ;
    }
    else
    {
        TreeNodeAM* pPar;
        while (!(pPar = pPtr->m_pParent)->m_bIsNil && pPtr == pPar->m_pRight)
            pPtr = pPar;
        pPtr = pPar;
    }
}




// @decomp va=0x140b2d530 symbol=SQString_ReleaseAM status=cleaned name=SQString::Release subsys=particles
extern "C" void SQString_ReleaseAM(SQStringObjAM* pStr)
{
    SQStringTableAM* pTab = pStr->m_pSS->m_pStrTable;
    s32 nIdx = static_cast<s32>(pStr->m_nHash % static_cast<s64>(pTab->m_nNumBuckets));
    SQStrBucketAM* pHead = &pTab->m_pBuckets[nIdx];
    s32* ppPrev = &pHead->m_nNext;
    SQStrBucketAM* pCur = pHead + (static_cast<s64>(*ppPrev) - 100000000);
    while (pCur->m_pObj != pStr)
    {
        ppPrev = &pCur->m_nChain;
        pCur = pCur + pCur->m_nChain;
    }
    if (pCur->m_nChain)
        *ppPrev += pCur->m_nChain;
    else
        *ppPrev = 0;
    pCur->m_nChain = 0;
    pCur->m_pObj = nullptr;
    pCur->_pad08 = 0;
    --pTab->m_nCount;
    reinterpret_cast<void(*)(SQStringObjAM*)>(pStr->vtable[0])(pStr);
    u64* pBucket = &g_nMemByBucket_14d4f3900[pTab->m_nBucket];
    size_t nSize = static_cast<size_t>(pStr->m_nLen + 0x48);
    IMemAllocAM* a = g_pMemAlloc_14d40b538;
    *pBucket -= nSize;
    g_nMemTotal_14d4f38f8 -= nSize;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = a;
    }
    a->Free(pStr);
}




static __forceinline void* ResolveHandleAM(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryAM* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}


static __forceinline void PurgeMemAM(void** ppMem, s64* pAlloc, s64 nGrow)
{
    if (nGrow >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            IMemAllocAM* a = g_pMemAlloc_14d40b538;
            if (!a)
            {
                a = CreateGlobalMemAlloc_140462930();
                p = *ppMem;
                g_pMemAlloc_14d40b538 = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAlloc = 0;
    }
}

// @decomp va=0x140b1caf0 symbol=UtlVecOuter_PurgeAM status=cleaned name=sub_140b1caf0 subsys=particles
extern "C" void UtlVecOuter_PurgeAM(UtlVecOuterAM* pVec)
{
    for (s32 i = pVec->m_nSize - 1; i >= 0; --i)
    {
        UtlVecInnerAM* pInner = &pVec->m_pMem[i];
        pInner->m_nSize = 0;
        PurgeMemAM(&pInner->m_pMem, &pInner->m_nAlloc, pInner->m_nGrow);
        PurgeMemAM(&pInner->m_pMem, &pInner->m_nAlloc, pInner->m_nGrow);
    }
    pVec->m_nSize = 0;
}


static __forceinline s64 CalcNewAllocAM(s64 nCurAlloc, s64 nGrow, s64 nMinSize)
{
    s64 nNew = nCurAlloc;
    if (nGrow)
    {
        s64 nAdj = nMinSize - 1;
        nNew = nAdj + (nGrow - (nAdj % nGrow));
    }
    else
    {
        if (!nNew)
            nNew = 1;
        while (nNew < nMinSize)
            nNew += nNew;
    }
    if (nNew < nMinSize)
    {
        if (nNew == 0 && nMinSize < 0)
            return -1;
        while (nNew < nMinSize)
            nNew = (nNew + nMinSize) / 2;
    }
    return nNew;
}






