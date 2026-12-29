// Wave 8 clean pure-integer functions (batch 1): SQ GC marks, containers, STL trees, and particle helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

extern "C" void MarkObjNX1(void* pObj, void** ppChain);
extern "C" void* ReallocArrayNX1(void* pOld, s32 nOld, s32 nNew, s32 nTag);
extern "C" void LockSlowNX1(volatile s32* pLock);
extern "C" u8 CheckArgNX1(void* pObj, s32 nArg, void* pType);
extern "C" s32 ThrowErrNX1(void* pVM, const char* pszMsg);
extern "C" void Dtor70NX1(void* pElem);
extern "C" void FreeSizedNX1(void* pMem, size_t nBytes);
extern "C" u8 IsValidHdrNX1(void* pWrap);
extern "C" void* GetEntryDescNX1(void* pWrap, s32 nIdx);
extern "C" s32 FindOrAddSymNX1(void* pTable, const char* pszName);
extern "C" u16 MapAddKeyNX1(void* pMap, void* pKey, s32* pVal);
extern "C" void StrMapLookupNX1(void* pMap, u16* pOut, const char* pszKey);
extern "C" void GrowArrNX1(void* pArr, s32 nCur, s32 nAdd);
extern "C" void* LookupTableNX1(void* pCtx, const void* pKey, void* pTable);
extern "C" void ErrorNX1(const char* fmt, ...);
extern "C" void* GetMemAllocNX1();
extern "C" u16 FindBucketKeyNX1(void* pTbl);
extern "C" void* PoolAllocNX1(void* pPool, u32 nBytes);
extern "C" void* MemSetNX1(void* dst, s32 val, size_t n);
extern "C" void* MemMoveNX1(void* dst, const void* src, size_t n);
extern "C" u8 FlushBufNX1(void* pBuf, const char* pData, u32 nLen);
extern "C" void* CopyStrNX1(void* pDst, const char* pSrc, size_t nLen);
extern "C" void BuildEvtNX1(void* pOut, void* pA, void* pB, void* pC, void* pD, void* pE);
extern "C" void PostEvtNX1(void* pArg1, void* pArg2);
extern "C" void* GetEvtEntNX1(void* pEnt);
extern "C" void SendNetMsgNX1(void* pSys, void* pTarget, void* pData, s32 nCount, void* pA, void* pB);
extern "C" void InitBaseF5BNX1(void* pThis);
extern "C" s32 Q_stricmpNX1(const char* a, const char* b);

struct SQSharedStateNX1
{
    u8 _pad00[0x4288];
    struct SQCollectableNX1* m_pGCChain; // +0x4288
};

struct SQCollectableNX1
{
    void* vftable;
    u32 m_nRefCount;            // +0x08
    u8 _pad0c[0x1c];
    SQCollectableNX1* m_pPrev;  // +0x28
    SQCollectableNX1* m_pNext;  // +0x30
    SQSharedStateNX1* m_pSS;    // +0x38
};

__forceinline void RemoveFromChainNX1(SQCollectableNX1** ppChain, SQCollectableNX1* pObj)
{
    if (pObj->m_pNext)
        pObj->m_pNext->m_pPrev = pObj->m_pPrev;
    else
        *ppChain = pObj->m_pPrev;
    if (pObj->m_pPrev)
        pObj->m_pPrev->m_pNext = pObj->m_pNext;
    pObj->m_pPrev = nullptr;
    pObj->m_pNext = nullptr;
}

__forceinline void AddToChainNX1(SQCollectableNX1** ppChain, SQCollectableNX1* pObj)
{
    pObj->m_pPrev = *ppChain;
    if (*ppChain)
        (*ppChain)->m_pNext = pObj;
    *ppChain = pObj;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b2e870 (196B) SQStructDef::vfunc_2 (Mark)
// ---------------------------------------------------------------------------
struct SQObjNX1 { u64 tag; void* val; };

struct SQStructDefNX1 : public SQCollectableNX1
{
    u8 _pad40[0x28];
    SQObjNX1 m_Name;            // +0x68
    u8 _pad78[0x08];
    SQObjNX1* m_pDefaults;      // +0x80
    u32 m_nDefaults;            // +0x88
};

// @decomp va=0x140b2e870 symbol=SQStructDef_MarkNX1 status=cleaned name=SQStructDef_MarkNX1 subsys=particles
void SQStructDef_MarkNX1(SQStructDefNX1* pThis, SQCollectableNX1** ppChain)
{
    if ((s32)pThis->m_nRefCount < 0)
        return;
    pThis->m_nRefCount |= 0x80000000u;
    MarkObjNX1(&pThis->m_Name, (void**)ppChain);
    for (u32 i = 0; i < pThis->m_nDefaults; ++i)
    {
        MarkObjNX1(&pThis->m_pDefaults[i], (void**)ppChain);
    }
    RemoveFromChainNX1(&pThis->m_pSS->m_pGCChain, pThis);
    AddToChainNX1(ppChain, pThis);
}

// ---------------------------------------------------------------------------
// 0x140b2e3c0 (186B) SQClosure::vfunc_2 (Mark)
// ---------------------------------------------------------------------------
struct SQClosureNX1 : public SQCollectableNX1
{
    u8 _pad40[0x10];
    SQObjNX1 m_Func;            // +0x50
    u8 _pad60[0x08];
    SQObjNX1* m_pOuterValues;   // +0x68
    u32 m_nOuterValues;         // +0x70
};

// @decomp va=0x140b2e3c0 symbol=SQClosure_MarkNX1 status=cleaned name=SQClosure_MarkNX1 subsys=particles
void SQClosure_MarkNX1(SQClosureNX1* pThis, SQCollectableNX1** ppChain)
{
    if ((s32)pThis->m_nRefCount < 0)
        return;
    pThis->m_nRefCount |= 0x80000000u;
    for (u32 i = 0; i < pThis->m_nOuterValues; ++i)
    {
        MarkObjNX1(&pThis->m_pOuterValues[i], (void**)ppChain);
    }
    MarkObjNX1(&pThis->m_Func, (void**)ppChain);
    RemoveFromChainNX1(&pThis->m_pSS->m_pGCChain, pThis);
    AddToChainNX1(ppChain, pThis);
}

// ---------------------------------------------------------------------------
// 0x140b29cc0 (85B) std::_Tree::_Erase (node size 0x30)
// 0x140b29800 (115B) std::_Tree::clear (node size 0x30)
// ---------------------------------------------------------------------------
struct TreeNode30NX1
{
    TreeNode30NX1* left;        // +0x00
    TreeNode30NX1* parent;      // +0x08
    TreeNode30NX1* right;       // +0x10
    u8 color;                   // +0x18
    u8 isNil;                   // +0x19
    u8 _pad1a[0x16];
}; // 0x30

struct TreeHead30NX1
{
    TreeNode30NX1* head;        // +0x00
    u64 size;                   // +0x08
};

// @decomp va=0x140b29cc0 symbol=Tree30_EraseSubtreeNX1 status=cleaned name=Tree30_EraseSubtreeNX1 subsys=particles
void Tree30_EraseSubtreeNX1(TreeHead30NX1* pTree, TreeNode30NX1* pRoot)
{
    for (TreeNode30NX1* pCur = pRoot; !pCur->isNil; pRoot = pCur)
    {
        Tree30_EraseSubtreeNX1(pTree, pCur->right);
        pCur = pCur->left;
        FreeSizedNX1(pRoot, 0x30);
    }
}

// @decomp va=0x140b29800 symbol=Tree30_ClearNX1 status=cleaned name=Tree30_ClearNX1 subsys=particles
void Tree30_ClearNX1(TreeHead30NX1* pTree)
{
    Tree30_EraseSubtreeNX1(pTree, pTree->head->parent);
    pTree->head->parent = pTree->head;
    pTree->head->left = pTree->head;
    pTree->head->right = pTree->head;
    pTree->size = 0;
}

// ---------------------------------------------------------------------------
// 0x140b2d190 (94B) SQType_GetCount
// ---------------------------------------------------------------------------
struct SQTypeDescNX1
{
    s32 m_nKind;        // +0x00
    u8 _pad04[0x04];
    s32 m_nCount;       // +0x08 (kind 1) or ptr (kind 2)
    s32 m_nNextOfs;     // +0x0c (kind 1)
};

// @decomp va=0x140b2d190 symbol=SQType_GetCountNX1 status=cleaned name=SQType_GetCountNX1 subsys=particles
s32 SQType_GetCountNX1(SQTypeDescNX1* pType)
{
    switch (pType->m_nKind)
    {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return 1;
    case 1:
        return SQType_GetCountNX1(pType + pType->m_nNextOfs) * pType->m_nCount;
    case 2:
        return *(s32*)((u8*)(*(void**)&pType->m_nCount) + 0x88);
    default:
        return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x140b343e0 (91B) SQSharedState_GrowStack
// ---------------------------------------------------------------------------
struct GrowBufNX1
{
    u8 _pad00[0x4430];
    s32 m_nTag;         // +0x4430
    u8 _pad4434[0x0c];
    void* m_pData;      // +0x4440
    s32 m_nCap;         // +0x4448
};

// @decomp va=0x140b343e0 symbol=GrowBuf_EnsureNX1 status=cleaned name=GrowBuf_EnsureNX1 subsys=particles
void* GrowBuf_EnsureNX1(GrowBufNX1* pThis, s32 nNeeded)
{
    if (pThis->m_nCap < nNeeded)
    {
        s32 nNew = nNeeded + (nNeeded >> 1);
        pThis->m_pData = ReallocArrayNX1(pThis->m_pData, pThis->m_nCap, nNew, pThis->m_nTag);
        pThis->m_nCap = nNew;
    }
    return pThis->m_pData;
}

// ---------------------------------------------------------------------------
// 0x140b1c8a0 (89B) RWLock_GetAt
// ---------------------------------------------------------------------------
struct LockedTableNX1
{
    void** m_pItems;    // +0x00
    u8 _pad08[0x78];
    volatile s32 m_nLock; // +0x80
};


// ---------------------------------------------------------------------------
// 0x140b1fec0 (77B)
// ---------------------------------------------------------------------------
struct SQFrameArgNX1
{
    u8 _pad00[0x08];
    void* m_pObj;       // +0x08
    s32 m_nType;        // +0x10
    u8 _pad14[0x04];
    s32 m_nVal;         // +0x18
    u8 _pad1c[0x04];
    u8 m_TypeDesc;      // +0x20
};

struct SQVMArgNX1
{
    u8 _pad00[0x58];
    SQFrameArgNX1* m_pArgs; // +0x58
};

// @decomp va=0x140b1fec0 symbol=SQVM_CheckArgTypeNX1 status=cleaned name=SQVM_CheckArgTypeNX1 subsys=particles
s32 SQVM_CheckArgTypeNX1(SQVMArgNX1* pVM)
{
    SQFrameArgNX1* pArgs = pVM->m_pArgs;
    void* pType = &pArgs->m_TypeDesc;
    s32 nVal;
    if (pArgs->m_nType == 0x5000004)
        nVal = (s32)*(f32*)&pArgs->m_nVal;
    else
        nVal = pArgs->m_nVal;
    if (!CheckArgNX1(pArgs->m_pObj, nVal, pType))
        return ThrowErrNX1(pVM, "index out of range");
    return 0;
}

// ---------------------------------------------------------------------------
// 0x140b12a70 (104B) array deleting destructor (0x70 stride)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b416e0 (98B)
// ---------------------------------------------------------------------------
struct HdrWrapNX1
{
    u8 _pad00[0x08];
    struct {
        u8 _pad00[0xc0];
        s32 m_nCount;   // +0xc0
    }* m_pHdr;          // +0x08
    struct {
        u8 _pad00[0x20];
        s32 m_nCount;   // +0x20
    }* m_pDyn;          // +0x10
};


// ---------------------------------------------------------------------------
// 0x140b38da0 (125B)
// ---------------------------------------------------------------------------
struct SymSlotNX1
{
    s32 m_nVal;
    u16 m_nKey;
    u16 m_nFlags;
};

extern u8 g_SymTblNX1;
extern SymSlotNX1* g_pSymArrNX1;
extern u8 g_StrMapNX1;
extern s32 g_nMaxValNX1;


// ---------------------------------------------------------------------------
// 0x140b1c970 (78B)
// ---------------------------------------------------------------------------
struct GrowStrMapNX1
{
    u8 _pad00[0x18];
    s32 m_nCount;       // +0x18
    u8 _pad1c[0x04];
    u8 m_Map;           // +0x20
};


// ---------------------------------------------------------------------------
// 0x140bb31e0 (72B)
// ---------------------------------------------------------------------------
extern u8 g_RecTblNX1;

struct RecInfoNX1
{
    u8 _pad00[0x74];
    u32 m_fFlags;       // +0x74
};

struct RecPairNX1
{
    void* p0;
    RecInfoNX1* pInfo;  // +0x08
};


// ---------------------------------------------------------------------------
// 0x140f6e800 (112B)
// ---------------------------------------------------------------------------
struct AllocVtblNX1
{
    u8 _pad00[0x28];
    void (*Free)(void* pSelf, void* pMem);
};

extern void* g_pMemAllocNX1;

__forceinline void* GetAllocNX1()
{
    void* p = g_pMemAllocNX1;
    if (!p)
    {
        p = GetMemAllocNX1();
        g_pMemAllocNX1 = p;
    }
    return p;
}

struct SListNodeNX1
{
    SListNodeNX1* next;
};

// @decomp va=0x140f6e800 symbol=SList_FreeAllAndDeleteNX1 status=cleaned name=SList_FreeAllAndDeleteNX1 subsys=particles
void* SList_FreeAllAndDeleteNX1(SListNodeNX1** ppHead)
{
    SListNodeNX1* pCur = *ppHead;
    while (pCur)
    {
        SListNodeNX1* pNext = pCur->next;
        void* pAlloc = GetAllocNX1();
        (*(AllocVtblNX1**)pAlloc)->Free(pAlloc, pCur);
        pCur = pNext;
    }
    FreeSizedNX1(ppHead, 0x20);
    return ppHead;
}

// ---------------------------------------------------------------------------
// 0x140b11f70 (278B)
// ---------------------------------------------------------------------------
struct BucketNodeNX1
{
    BucketNodeNX1* next;    // +0x00
    BucketNodeNX1* prev;    // +0x08
    BucketNodeNX1** ppHead; // +0x10
};

struct ReparentObjNX1
{
    u8 _pad00[0xa0];
    BucketNodeNX1 m_Node;   // +0xa0
    u8 _padB8[0x70];
    const char* m_pszName;  // +0x128
    u8 _pad130[0x10];
    void* m_pData;          // +0x140
    s32 m_nCount;           // +0x148
};

struct GlobalMgrNX1
{
    u8 _pad00[0x100];
    LockedTableNX1* m_pTbl; // +0x100
};

extern GlobalMgrNX1* g_pMgrNX1;


// ---------------------------------------------------------------------------
// 0x140f65bf0 (285B)
// ---------------------------------------------------------------------------
struct PoolOwnerNX1
{
    void* m_pVal;           // +0x00
    u8 _pad08[0xd8];
    void* m_pListHead;      // +0xe0
};

struct PoolCtxNX1
{
    u8 _pad00[0x44];
    s32 m_nTotal;           // +0x44
};

struct PoolHolderNX1
{
    u8 _pad00[0x08];
    void* m_pPool;          // +0x08
};

struct GlobalPairNX1
{
    u8 _pad00[0x10];
    void* m_pDefault;       // +0x10
};

extern GlobalPairNX1* g_pGlobalPairNX1;
extern void* g_pItemVtblNX1;


// ---------------------------------------------------------------------------
// 0x140b25130 (195B)
// ---------------------------------------------------------------------------
struct StrBufNX1
{
    u8 _pad00[0xf14];
    char m_Buf[0x400];      // +0xf14
    u32 m_nLen;             // +0x1314
};


// ---------------------------------------------------------------------------
// 0x140b24320 (154B)
// ---------------------------------------------------------------------------
struct StdStrNX1
{
    union {
        char buf[16];
        const char* ptr;
    } u;
    size_t len;
    size_t cap;
};

struct PairRecNX1
{
    s32 a;
    s32 b;
    StdStrNX1 s1;
    StdStrNX1 s2;
};

__forceinline void CopyStdStrNX1(StdStrNX1* pDst, const StdStrNX1* pSrc)
{
    if (pDst != pSrc)
    {
        const char* p = (pSrc->cap < 16) ? pSrc->u.buf : pSrc->u.ptr;
        CopyStrNX1(pDst, p, pSrc->len);
    }
}

struct StdStrCtorNX1
{
    union {
        char buf[16];
        const char* ptr;
    } u;
    size_t len;
    size_t cap;
    StdStrCtorNX1() : len(0), cap(15) { u.buf[0] = 0; }
};

struct PairRecCtorNX1
{
    s32 a;
    s32 b;
    StdStrCtorNX1 s1;
    StdStrCtorNX1 s2;
};

__forceinline void CopyStdStrCtorNX1(StdStrCtorNX1* pDst, const StdStrCtorNX1* pSrc)
{
    if (pDst != pSrc)
    {
        const char* p = (pSrc->cap < 16) ? pSrc->u.buf : pSrc->u.ptr;
        CopyStrNX1(pDst, p, pSrc->len);
    }
}


// ---------------------------------------------------------------------------
// 0x140b18ca0 (325B)
// ---------------------------------------------------------------------------
struct PCollOpVtblNX1
{
    u8 _pad00[0x130];
    bool (*IsActive)(void* pSelf, void* pColl, u8* pCtx);
};

struct PCollChildEntryNX1
{
    u8 _pad00[0x1c];
    u8 m_bFlag1c;           // +0x1c
    u8 _pad1d[0x03];
}; // 0x20

struct PCollDefNX1
{
    u8 _pad00[0x268];
    void** m_pOps;          // +0x268
    u8 _pad270[0x10];
    s32 m_nOpCount;         // +0x280
    u8 _pad284[0x44];
    PCollChildEntryNX1* m_pChildInfo; // +0x2c8
    u8 _pad2d0[0x98];
    s64* m_pOpOffsets;      // +0x368
};

struct PCollStateNX1
{
    u8 _pad00[0x5c];
    s32 m_nActiveParticles; // +0x5c
    u8 _pad60[0x38];
    PCollDefNX1* m_pDef;    // +0x98
    u8 _padA0[0x08];
    u8 m_bFlagA8;           // +0xa8
    u8 _padA9[0x05];
    u8 m_bFlagAE;           // +0xae
    u8 _padAF[0x09];
    struct {
        u8 _pad00[0x0e];
        u8 m_bFlag0e;
    }* m_pParentState;      // +0xb8
    u8 _padC0[0x79];
    u8 m_bFinished;         // +0x139
    u8 _pad13a[0x26];
    u8* m_pCtxBase;         // +0x160
    PCollStateNX1* m_pNext; // +0x168
    u8 _pad170[0x30];
    PCollStateNX1* m_pChild;// +0x1a0
    u8 _pad1a8[0x548];
    u32 m_fFlags6f0;        // +0x6f0
};


// ---------------------------------------------------------------------------
// 0x140b37e10 (222B)
// ---------------------------------------------------------------------------
struct EvtSysVtblNX1
{
    u8 _pad00[0x18];
    void (*Dispatch)(void* pSelf, void* pEvt, u32 nArg, void* pCb, void* pExtra);
};

extern void* g_pEvtSysNX1;
extern void* g_pEvtCbVtblNX1;
extern struct {
    u8 _pad00[0x6c];
    s32 m_bActive;
}* g_pEvtFlagNX1;

struct EvtCbNX1
{
    void* vftable;
    s32 m_nZero;
    s32 _pad0c;
    void* m_pArg118;
    void* m_pArg130;
    s32 m_nArg120;
};


// ---------------------------------------------------------------------------
// 0x140be84d0 (224B)
// ---------------------------------------------------------------------------
struct NetArgNX1
{
    u64 val;
    u32 _pad08;
    u32 type;
};

struct ArrayPropVtblNX1
{
    void (*Change)(void* pSelf, u32* pElem);
};

struct ArrayPropEntNX1
{
    u8 _pad00[0x5e70];
    u32 m_nMaxVal;          // +0x5e70
    u8 _pad5e74[0xc94];
    ArrayPropVtblNX1* m_pVtbl; // +0x6b08
    u8 _pad6b10[0x18];
    u32 m_Vals[1];          // +0x6b28
};

extern void* g_pNetTargetNX1;
extern void* g_pNetSysNX1;


// ---------------------------------------------------------------------------
// 0x140b29ad0 (209B) std::_Tree::find for (int, std::string) key
// ---------------------------------------------------------------------------
struct StrKeyNX1
{
    s32 nId;
    s32 _pad04;
    StdStrNX1 str;
};

struct StrTreeNodeNX1
{
    StrTreeNodeNX1* left;   // +0x00
    StrTreeNodeNX1* parent; // +0x08
    StrTreeNodeNX1* right;  // +0x10
    u8 color;               // +0x18
    u8 isNil;               // +0x19
    u8 _pad1a[0x06];
    StrKeyNX1 key;          // +0x20
};

__forceinline bool StrKeyLessNX1(const StrKeyNX1& a, const StrKeyNX1& b)
{
    if (a.nId != b.nId)
        return a.nId < b.nId;
    const char* pa = (a.str.cap < 16) ? a.str.u.buf : a.str.u.ptr;
    const char* pb = (b.str.cap < 16) ? b.str.u.buf : b.str.u.ptr;
    return Q_stricmpNX1(pa, pb) < 0;
}


// ---------------------------------------------------------------------------
// 0x140f5be10 (363B)
// ---------------------------------------------------------------------------
struct PhysInitCbVtblNX1
{
    u8 _pad00[0x20];
    void (*OnInit)(void* pSelf, void* pObj);
};

struct PhysObjNX1
{
    void* vftable;          // +0x00
    u8 _pad08[0x08];
    s32 m_n10;              // +0x10
    s32 m_n14;              // +0x14
    s32 m_n18;              // +0x18
    u8 _pad1c[0x04];
    u64 m_q20;              // +0x20
    u64 m_q28;              // +0x28
    u64 m_q30;              // +0x30
    s32 m_n38;              // +0x38
    u64 m_q3c;              // +0x3c
    u64 m_q44;              // +0x44
    u64 m_q4c;              // +0x4c
    u8 _pad54[0x04];
    u64 m_q58;              // +0x58
    u64 m_q60;              // +0x60
    s32 m_n68;              // +0x68
    u8 _pad6c[0x04];
    u64 m_q70;              // +0x70
    u8* m_p78;              // +0x78
    u8* m_p80;              // +0x80
    u64 m_q88;              // +0x88
    u32 m_n90;              // +0x90
    u32 m_n94;              // +0x94
    u32 m_n98;              // +0x98
    s32 m_n9c;              // +0x9c
    u64 m_qA0;              // +0xa0
    u64 m_qA8;              // +0xa8
    s32 m_nB0;              // +0xb0
    u8 _padB4[0x04];
    u64 m_qB8;              // +0xb8
    u64 m_qC0;              // +0xc0
    u8 _padC8[0x08];
    u8 m_Mat[0x30];         // +0xd0
    u8 m_Extra[0x10];       // +0x100
    s32 m_n110;             // +0x110
    u64 m_q114;             // +0x114
    u8 _pad11c[0x04];
    u64 m_q120;             // +0x120
    u8 _pad128[0x2d38];
    s32 m_n2e60;            // +0x2e60
    u8 _pad2e64[0x1c];
    s32 m_n2e80;            // +0x2e80
};

extern void* g_pPhysObjVtblNX1;


} // extern "C"
