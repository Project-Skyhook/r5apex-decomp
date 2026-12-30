// Squirrel VM object allocators, string lookup/release, and refcount helpers.
// @decomp-flags /fp:precise

#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <stdint.h>
#include <stddef.h>

// --- particle_sq_b2 ---
namespace detail_particle_sq_b2
{
// Particle system Squirrel string lookup bindings.


using namespace ScriptNumeric;

extern "C" void*** g_pObj_PSQ2;
extern "C" const char g_Empty_bc8600[];
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

static FORCEINLINE s32 FinishOne_PSQ2(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Squirrel binding that looks up a string key via vtable +0x2E0, falling back to arg 2 if null.
// @decomp va=0x140bc7ad0 symbol=SQ_LookupStr2e0_bc7ad0 status=cleaned name=SQ_LookupStringOrDefault2E0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_LookupStr2e0_bc7ad0(VM* vm)
{
    const Value* args = vm->args;
    const char* fallback = reinterpret_cast<const char*>(args[2].object) + 0x40;
    const char* key = reinterpret_cast<const char*>(args[1].object) + 0x40;
    const char* res = reinterpret_cast<const char*(*)(void*, const char*)>((*g_pObj_PSQ2)[0x2e0 / 8])(g_pObj_PSQ2, key);
    SQ_PushString_141061A50(vm, res ? res : fallback, -1);
    return FinishOne_PSQ2(vm);
}

// Squirrel binding that looks up a string key via vtable +0x2F0, falling back to arg 2 if null.
// @decomp va=0x140bc7de0 symbol=SQ_LookupStr2f0_bc7de0 status=cleaned name=SQ_LookupStringOrDefault2F0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_LookupStr2f0_bc7de0(VM* vm)
{
    const Value* args = vm->args;
    const char* fallback = reinterpret_cast<const char*>(args[2].object) + 0x40;
    const char* key = reinterpret_cast<const char*>(args[1].object) + 0x40;
    const char* res = reinterpret_cast<const char*(*)(void*, const char*)>((*g_pObj_PSQ2)[0x2f0 / 8])(g_pObj_PSQ2, key);
    SQ_PushString_141061A50(vm, res ? res : fallback, -1);
    return FinishOne_PSQ2(vm);
}
} // namespace detail_particle_sq_b2

// --- particles_alloc_med ---
namespace detail_particles_alloc_med
{
// Allocator, container, Squirrel string release, and entity destructor helpers.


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
} // namespace detail_particles_alloc_med

// --- particles_clusters_v2 ---
namespace detail_particles_clusters_v2
{
// Exact-template particle, entity, tree, and Squirrel object release helpers.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct IMemAllocCV2 {
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct CEntInfoCV2 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleCV2 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct Vec3CV2 {
    f32 x, y, z;
};

struct TreeNodeCV2 {
    u16 m_nLeft;    // +0x00
    u16 m_nRight;   // +0x02
    u16 m_nParent;  // +0x04
    u8  pad06[0x32];
}; // size 0x38

struct SQSharedStateCV2 {
    u8  pad00[0x4430];
    s32 m_nBucket;
};

struct SQObjBaseCV2 {
    void**            vtable;     // +0x00
    u8                pad08[0x10];
    s32               m_nBucket;  // +0x18
    u8                pad1C[0x1C];
    SQSharedStateCV2* m_pSS;      // +0x38
};

struct EffectDescCV2 {
    u32 m_n00;
    u32 m_n04;
    u32 m_n08;
    u32 m_n0C;
    u32 m_n10;
    u32 m_n14;
    u32 m_n18;
    u32 m_n1C;
};

extern "C" {
    extern CEntInfoCV2 g_EntityListCV2[];
    extern IMemAllocCV2* g_pMemAllocCV2;
    extern u64 g_nMemTotalCV2;
    extern u64 g_nMemByBucketCV2[];
    extern TreeNodeCV2* g_pTreeNodesCV2;
    extern u16 g_wTreeRootCV2;
    extern u8 g_bFlagCV2;
    extern const char g_szWarnFlagCV2[];
    extern const char g_szWarnA_CV2[];
    extern const char g_szWarnB_CV2[];
    extern const char g_szWarnNullCV2[];
    extern u8 g_TypeCV2[];
    extern Vec3CV2 g_VecZeroCV2;
    extern s32 g_nOffBaseCV2;
    extern s32 g_nOffStrideCV2;
    extern s32 g_nOffFieldA_CV2;
    extern s32 g_nOffFieldB_CV2;
    extern s32 g_nOffMinsCV2;
    extern s32 g_nOffMaxsCV2;
    extern s32 g_nOffExtCV2;

    extern IMemAllocCV2* CreateMemAllocCV2();
    extern void UpdateBoundsCV2(u8* pEnt);
    extern TreeNodeCV2* GetTreeNodeCV2(void* pTree, u16 nIdx);
    extern bool IsBoxRotatedCV2(u8* pCol);
    extern void TransformAABBCV2(const u8* pMat, const Vec3CV2* pMins, const Vec3CV2* pMaxs, Vec3CV2* pOutMins, Vec3CV2* pOutMaxs);
    extern void CopyStrBufCV2(u8* pDst, const char* pszSrc, size_t nLen);
    extern s32  CheckSlotCV2(s32 nSlot);
    extern s32  ReleaseSlotCV2(s32 nSlot);
    extern void* GetObjCheckedCV2(void* pVM, void* pArg, void* pType);
    extern void EmitEffectCV2(u8* pSlot, const Vec3CV2* pDesc, u64 a, u64 b, f32 flScale);
}

__forceinline void* CEntityHandleCV2::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoCV2* pInfo = &g_EntityListCV2[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void ReleaseSQSharedCV2(SQObjBaseCV2* pObj, size_t nSize) {
    typedef void (*FnDtor)(void*, s32);
    reinterpret_cast<FnDtor>(pObj->vtable[0])(pObj, 0);
    SQSharedStateCV2* pSS = pObj->m_pSS;
    g_nMemTotalCV2 -= nSize;
    g_nMemByBucketCV2[pSS->m_nBucket] -= nSize;
    IMemAllocCV2* a = g_pMemAllocCV2;
    if (!a) {
        a = CreateMemAllocCV2();
        g_pMemAllocCV2 = a;
    }
    a->Free(pObj);
}

static __forceinline void ReleaseSQDirectCV2(SQObjBaseCV2* pObj, size_t nSize) {
    typedef void (*FnDtor)(void*, s32);
    reinterpret_cast<FnDtor>(pObj->vtable[0])(pObj, 0);
    u64* pBucket = &g_nMemByBucketCV2[pObj->m_nBucket];
    g_nMemTotalCV2 -= nSize;
    *pBucket -= nSize;
    IMemAllocCV2* a = g_pMemAllocCV2;
    if (!a) {
        a = CreateMemAllocCV2();
        g_pMemAllocCV2 = a;
    }
    a->Free(pObj);
}

// @decomp va=0x140b1d9c0 symbol=SQArray_ReleaseCV2 status=cleaned name=SQArray::Release subsys=particles
extern "C" void SQArray_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0x58);
}

// @decomp va=0x140b35c50 symbol=SQStructDef_ReleaseCV2 status=cleaned name=SQStructDef::Release subsys=particles
extern "C" void SQStructDef_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0xA0);
}

// @decomp va=0x140b36ac0 symbol=SQTable_ReleaseCV2 status=cleaned name=SQTable::Release subsys=particles
extern "C" void SQTable_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0x68);
}

// @decomp va=0x140b2bb10 symbol=SQClosure_ReleaseCV2 status=cleaned name=SQClosure::Release subsys=particles
extern "C" void SQClosure_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQDirectCV2(pObj, 0x78);
}

// @decomp va=0x140b2ed90 symbol=SQNativeClosure_ReleaseCV2 status=cleaned name=SQNativeClosure::Release subsys=particles
extern "C" void SQNativeClosure_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQDirectCV2(pObj, 0xA0);
}







static __forceinline size_t StrLenPlusOneCV2(const char* s) {
    if (!s) {
        return 0;
    }
    size_t n = 0;
    while (s[n] != 0) {
        ++n;
    }
    return n + 1;
}




// @decomp va=0x140b61590 symbol=EntCV2_ReleaseSlotAC0 status=cleaned name=EntCV2_ReleaseSlotAC0 subsys=particles
extern "C" s32 EntCV2_ReleaseSlotAC0(u8* pSelf) {
    if (g_bFlagCV2) {
        DevWarning_8ddb70(g_szWarnFlagCV2);
        return 0;
    }
    s32 nSlot = *reinterpret_cast<s32*>(pSelf + 0xAC0);
    if (nSlot == 0x3FFF) {
        return 0;
    }
    if (CheckSlotCV2(nSlot) != 0x3FFF) {
        DevWarning_8ddb70(g_szWarnA_CV2);
    }
    return ReleaseSlotCV2(nSlot);
}

// @decomp va=0x140b61600 symbol=EntCV2_ReleaseSlotAC4 status=cleaned name=EntCV2_ReleaseSlotAC4 subsys=particles
extern "C" s32 EntCV2_ReleaseSlotAC4(u8* pSelf) {
    if (g_bFlagCV2) {
        DevWarning_8ddb70(g_szWarnFlagCV2);
        return 0;
    }
    s32 nSlot = *reinterpret_cast<s32*>(pSelf + 0xAC4);
    if (nSlot == 0x3FFF) {
        return 0;
    }
    if (CheckSlotCV2(nSlot) != 0x3FFF) {
        DevWarning_8ddb70(g_szWarnB_CV2);
    }
    return ReleaseSlotCV2(nSlot);
}
} // namespace detail_particles_clusters_v2

// --- particles_sq_core1 ---
namespace detail_particles_sq_core1
{
// Squirrel object, vector, and struct-instance refcount helpers.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct IMemAllocSQC {
    virtual void v0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};

struct SQRefObjSQC {
    void** vtable;
    u32    m_nRefCount;
};

struct SQObjectSQC {
    u32 type;
    u32 pad04;
    union {
        s32          nInt;
        f32          flVal;
        SQRefObjSQC* pRef;
        u64          uVal;
    };
}; // size 0x10

struct SQVecItemSQC {
    SQObjectSQC val;
    u8          pad10[0x18];
}; // size 0x28

struct SQSharedStateSQC {
    u8  pad00[0x4258];
    void* m_pMgr;      // +0x4258
    u8  pad4260[0x4388 - 0x4260];
    typedef void (*FnPrint)(void*, const char*, ...);
    FnPrint m_pPrint;  // +0x4388
    typedef s32 (*FnTop)(void*);
    FnTop   m_pTop;    // +0x4390
    u8  pad4398[0x4430 - 0x4398];
    s32 m_nBucket;     // +0x4430
};

struct SQVM_SQC {
    u8                pad00[0x58];
    SQObjectSQC*      m_pStackBase;
    SQSharedStateSQC* m_pSS;
    u8                pad68[0x78 - 0x68];
    s32               m_nTop;
    u8                pad7C[0x88 - 0x7C];
    SQObjectSQC*      m_pStack;
};

struct SQArraySQC {
    u8           pad00[0x48];
    SQObjectSQC* m_pValues;
    s32          m_nSize;
};

struct SQVecSQC {
    s32          m_nBucket;
    u32          m_nPad04;
    SQObjectSQC* m_pVals;
    u32          m_nSize;
    u32          m_nAllocated;
};

struct SQVec28SQC {
    s32           m_nBucket;
    u32           m_nPad04;
    SQVecItemSQC* m_pVals;
    u32           m_nSize;
    u32           m_nAllocated;
};

extern "C" {
    extern IMemAllocSQC* g_pMemAllocSQC;
    extern IMemAllocSQC* CreateGlobalMemAllocSQC();
    extern u64 g_nMemTotalSQC;
    extern u64 g_nMemByBucketSQC[];
    extern const char g_szErrOOBSQC[];
    extern const char g_szErrEmptySQC[];
    extern const char g_szErrFmt1SQC[];
    extern const char g_szErrFmt2SQC[];
    extern const char g_szEmptyStrSQC[];
    extern const char g_szPrintFmtSQC[];

    extern void* SQReallocSQC(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nBucket);
    extern s32   SQThrowSQC(SQVM_SQC* vm, const char* fmt, ...);
    extern void* SQTableCreateSQC();
    extern void* SQTableInitSQC(void* pTbl, u32 nFlags);
    extern void  SQStructInstDtorSQC(void* pInst);
    extern void* SQArrayCreateSQC(void* pSS, s32 nSize);
    extern void* SQStrLookupSQC(s32 nId);
    extern void* SQStrTableAddSQC(void* pTbl, void* pStr, s32 nHash);
    extern s32   SQCheckFuncSQC();
    extern void  SQToStringSQC(SQVM_SQC* vm, SQObjectSQC* pSrc, SQObjectSQC* pDst);
    extern void  SQWarnCastSQC(SQVM_SQC* vm, const char* pszFmt, const char* pszArg, const char* pszStr);
    extern void  SQMgrDoASQC(void* pMgr, const char* pszStr);
    extern void  SQMgrDoBSQC(void* pMgr, const char* pszStr);
    extern s32   SQCheckArgsSQC(SQVM_SQC* vm, s32 nCount);
}

static __forceinline IMemAllocSQC* GetAllocSQC() {
    IMemAllocSQC* a = g_pMemAllocSQC;
    if (!a) {
        a = CreateGlobalMemAllocSQC();
        g_pMemAllocSQC = a;
    }
    return a;
}

static __forceinline void SQReleaseRefSQC(SQRefObjSQC* pRef) {
    if (--pRef->m_nRefCount == 0) {
        typedef void (*FnRelease)(SQRefObjSQC*);
        reinterpret_cast<FnRelease>(pRef->vtable[1])(pRef);
    }
}

static __forceinline void SQAssignSQC(SQObjectSQC* dst, const SQObjectSQC& src) {
    if (src.type & 0x08000000u) {
        ++src.pRef->m_nRefCount;
    }
    if (dst->type & 0x08000000u) {
        SQRefObjSQC* pOld = dst->pRef;
        *dst = src;
        SQReleaseRefSQC(pOld);
    } else {
        *dst = src;
    }
}

static __forceinline void SQAssignNoIncSQC(SQObjectSQC* dst, const SQObjectSQC& src) {
    if (dst->type & 0x08000000u) {
        SQRefObjSQC* pOld = dst->pRef;
        *dst = src;
        SQReleaseRefSQC(pOld);
    } else {
        *dst = src;
    }
}


struct SQStructDefSQC {
    u8          pad00[0x60];
    s32         m_nCount;
    u32         m_nPad64;
    SQObjectSQC m_Obj;
};




// @decomp va=0x140b2d6c0 symbol=SQWeakRefSQC_Release status=cleaned name=SQWeakRefSQC_Release subsys=particles
struct SQWeakRefSQC {
    void**      vtable;
    u8          pad08[0x18 - 0x08];
    s32         m_nBucket;
    u8          pad1C[0x28 - 0x1C];
    SQObjectSQC m_Obj;
};

extern "C" void SQWeakRefSQC_Release(SQWeakRefSQC* pWeak) {
    if (pWeak->m_Obj.type & 0x08000000u) {
        u8* pTarget = reinterpret_cast<u8*>(pWeak->m_Obj.pRef);
        *reinterpret_cast<void**>(pTarget + 0x10) = nullptr;
    }
    typedef void (*FnDtor)(SQWeakRefSQC*, s32);
    reinterpret_cast<FnDtor>(pWeak->vtable[0])(pWeak, 0);
    s32 nBucket = pWeak->m_nBucket;
    g_nMemByBucketSQC[nBucket] -= 0x38;
    g_nMemTotalSQC -= 0x38;
    GetAllocSQC()->Free(pWeak);
}

struct SQStructInstSQC {
    u8                pad00[0x38];
    SQSharedStateSQC* m_pSS;
    s32               m_nFieldCount;
    u32               m_nPad44;
    SQObjectSQC       m_Fields[1];
};
} // namespace detail_particles_sq_core1

// --- particles_sq_misc ---
namespace detail_particles_sq_misc
{
// Squirrel wrappers for entity/player/stringtable/particle system helpers.


struct SQRefObjM
{
    void** vtbl;
    u32 refCount;
};

struct SQObjM
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        s64 m_iVal;
        f32 m_fVal;
        SQRefObjM* m_pRef;
        struct
        {
            u8 _pad[0x40];
            char m_szData[1];
        }* m_pString;
    };
};

struct SQSharedStateM
{
    u8 _pad00[0x4428];
    void* m_pErrorContext;
    s32 m_nAllocBucket;
    u32 _pad4434;
    s32 m_nErrorFlag;
};

struct HSQUIRRELVM_M
{
    u8 _pad00[0x58];
    SQObjM* m_pStackBase;
    SQSharedStateM* m_pSharedState;
    u8 _pad68[0x10];
    s32 m_nTop;
    u32 _pad7c;
    u8 _pad80[0x08];
    SQObjM* m_pStack;
};

struct EntClassM
{
    u8 _pad00[0x78];
    const char* m_pszClassName;
};

struct EntityListSlotM
{
    u8 _pad00[0x34];
    s32 m_nMaxPlayers;
    u8 _pad38[0x40];
    u8* m_pSlotsBase; // +0x78
};

struct PlayerStateM
{
    u8 _pad00[0x6300];
    s32 m_nState;
};

struct ClientEntM
{
    u8 _pad00[0x24c4];
    u8 m_bFlag24c4;
    u8 m_bFlag24c5;
    u8 m_bFlag24c6;
    u8 _pad24c7;
    f32 m_flVal24c8;
};

extern "C" {
extern u8 g_EntityClass_1423a29d0[];
extern void*** g_pEngineClient_14d4ec388;
extern void*** g_pObj_14234a768;
extern void*** g_pStringTable_14d4ec378;
extern EntityListSlotM* g_pEntGlobals_14d4ec368;
extern const char g_szEmpty_141324120[];

void* SQ_GetEntityChecked_141056980(HSQUIRRELVM_M* v, const SQObjM* pObj, void* pClass);
u8 sq_getentity_1410586e0(HSQUIRRELVM_M* v, void** ppEnt);
void ScriptError_1408ddb70(const char* pszFmt, ...);
void SQ_ThrowVMError_141055b50(void* pErrCtx, HSQUIRRELVM_M* v);
void sq_pushbool_141061cd0(HSQUIRRELVM_M* v, u32 bVal);
void sq_pushstring_141061a50(HSQUIRRELVM_M* v, const char* pszStr, s32 nLen);
void sq_pushentity_140b38440(HSQUIRRELVM_M* v, void* pEnt);
s32 strcasecmp_140466d30(const char* a, const char* b);

void fn_140bb52e0(void* a, void* b);
s32 fn_140bb5bb0(s32 a, s32 b);
void fn_140bb61d0(void* ent, s32 a, s32 b, f32 c);
u8 fn_140bb5e10(const char* s, u8 b);
void fn_140b82dd0(void* e1, s32 a, void* e2, s32 b, s32 c);
void fn_140b82a30(void* e, s32 a, s32 b);
void fn_140b82bf0(void* e1, s32 a, void* e2);
void fn_140b82b40(void* e, s32 a, const void* v);
void fn_140b828a0(void* e, s32 a, const void* v);
void fn_140d743f0(void* e);
void fn_140d74490(void* e, s32 z);
void UTIL_Remove_140e37010(void* e);
void* fn_140b826f0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2);
void* fn_140b82560(void* e, s32 a, s32 b, s32 c);
void fn_140b821a0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2, s32 d, s32 f);
void fn_140b81de0(void* e, s32 a, s32 b, s32 c, const void* v1, const void* v2);
void fn_140b81ac0(void* e, s32 a, s32 b, s32 c, s32 d, s32 f);
void fn_140b81790(void* e, s32 a, s32 b, s32 c);
void fn_140b711f0(void* e, s32 a, s32 b, const void* v, s32 c, s32 d, s32 f);
void fn_140b68420(void* e, s32 z);
u8 fn_140b657a0(const char* s);
}

static FORCEINLINE s32 FinishM(HSQUIRRELVM_M* v, s32 nRet)
{
    SQSharedStateM* pSS = v->m_pSharedState;
    if (pSS->m_nErrorFlag == 0)
        return nRet;
    SQ_ThrowVMError_141055b50(pSS->m_pErrorContext, v);
    return -1;
}

static FORCEINLINE s32 ReadIntM(const SQObjM* pArg)
{
    return (pArg->m_nType == 0x5000002) ? static_cast<s32>(pArg->m_iVal) : static_cast<s32>(pArg->m_fVal);
}

static FORCEINLINE f32 ReadFloatM(const SQObjM* pArg)
{
    return (pArg->m_nType == 0x5000004) ? pArg->m_fVal : static_cast<f32>(static_cast<s32>(pArg->m_iVal));
}

static FORCEINLINE void* GetEntM(HSQUIRRELVM_M* v, const SQObjM* pArg)
{
    SQObjM tmp = *pArg;
    return SQ_GetEntityChecked_141056980(v, &tmp, g_EntityClass_1423a29d0);
}

static FORCEINLINE void* GetEntArgM(HSQUIRRELVM_M* v, s32 idx)
{
    SQObjM tmp = v->m_pStackBase[idx];
    return SQ_GetEntityChecked_141056980(v, &tmp, g_EntityClass_1423a29d0);
}

static FORCEINLINE void PushIntM(HSQUIRRELVM_M* v, s32 val)
{
    SQObjM obj;
    obj.m_nType = 0x5000002;
    obj.m_nPad = 0;
    obj.m_iVal = 0;
    *reinterpret_cast<s32*>(&obj.m_iVal) = val;
    SQObjM* slot = &v->m_pStack[v->m_nTop++];
    if (slot->m_nType & 0x8000000)
    {
        SQRefObjM* old = slot->m_pRef;
        *slot = obj;
        if (--old->refCount == 0)
            reinterpret_cast<void(*)(SQRefObjM*)>(old->vtbl[1])(old);
    }
    else
    {
        *slot = obj;
    }
}

static FORCEINLINE void* CheckParticleSystemM(HSQUIRRELVM_M* v)
{
    SQObjM* args = v->m_pStackBase;
    void* ent = GetEntM(v, &args[1]);
    if (ent)
    {
        const char* cls = reinterpret_cast<EntClassM*>(ent)->m_pszClassName;
        if (!cls)
            cls = g_szEmpty_141324120;
        if (strcasecmp_140466d30(cls, "info_particle_system") == 0)
            return ent;
    }
    ScriptError_1408ddb70("Entity is not a particle system");
    return nullptr;
}


// @decomp va=0x140bc6060 symbol=SQ_Particle_PlayerV490 status=cleaned name=SQ_Particle::PlayerV490 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Particle_PlayerV490(HSQUIRRELVM_M* v)
{
    void* ent = GetEntM(v, &v->m_pStackBase[1]);
    if (ent && reinterpret_cast<u8(*)(void*)>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
    {
        void*** eng = g_pEngineClient_14d4ec388;
        u16 idx = *reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(ent) + 0x58);
        reinterpret_cast<void(*)(void*, u32)>((*eng)[0x490 / 8])(eng, idx);
    }
    else
    {
        ScriptError_1408ddb70("First argument is not a player");
    }
    return FinishM(v, 0);
}






// @decomp va=0x140bc7a70 symbol=SQ_Particle_StrBoolRetBool status=cleaned name=SQ_Particle::StrBoolRetBool subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_Particle_StrBoolRetBool(HSQUIRRELVM_M* v)
{
    SQObjM* args = v->m_pStackBase;
    const char* s = args[1].m_pString->m_szData;
    bool flag = (static_cast<s32>(args[2].m_iVal) != 0);
    sq_pushbool_141061cd0(v, fn_140bb5e10(s, flag));
    return FinishM(v, 1);
}
} // namespace detail_particles_sq_misc

// --- particles_sqalloc ---
namespace detail_particles_sqalloc
{
// Squirrel VM heap object allocators, table node pools, and string helpers.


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
} // namespace detail_particles_sqalloc

