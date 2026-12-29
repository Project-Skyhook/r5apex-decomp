// Particle entity lists, CUtlMemory/CUtlVector cleanup, tree erasure, and purge helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- particles_gold_noxmm1 ---
namespace detail_particles_gold_noxmm1
{
// Clean low-call pure-integer particle, entity-list, and collision helpers.


extern "C" __declspec(dllimport) void EnterCritGNX(void* pCrit);
extern "C" __declspec(dllimport) void LeaveCritGNX(void* pCrit);
extern "C" __declspec(dllimport) u32 GetCurrentThreadIdGNX();
extern "C" void* __stdcall JobAllocGNX(void* pQueue, u32 nSize, u32 nAlign);
extern "C" void __stdcall JobSubmitGNX(void* pQueue, u32 nSize);
extern "C" void* AllocTagGNX(u32 nSize, u8 nTag);
extern "C" void FinishBatchGNX(void* pStart, void* pEnd, void* pCtx);
extern "C" void SpinLockSlowGNX(volatile s32* pLock);
extern "C" u16* LookupSymGNX(void* pMap, u16* pOut, void* pKey);
extern "C" const char* GetActNameGNX(s32 nAct);
extern "C" void FreeSlotGNX(void* pPool, u16 nIdx);
extern "C" void UpdateSlotGNX(void* pCol, u16 nIdx);
extern "C" void UpdateColBoundsGNX(void* pCol, void* pMins, void* pMaxs);
extern "C" void RemoveEntImmediateGNX(void* pEnt);
extern "C" void EnqueueRemoveGNX(void* pQueue, void* pEntPtr);
extern "C" void WarnGNX(const char* fmt, ...);
extern "C" s32 StrToIntGNX(const char* s, const char** endp, s32 base);
extern "C" void BaseDtorGNX(void* pSub);
extern "C" void JobFn1GNX();
extern "C" void JobFn2GNX();
extern "C" u8 RegCb1GNX(void* pFn, s32 a, s64 b, s32 c);
extern "C" void RegCb2GNX(void* pFn, s32 a, s64 b, s32 c, void* d, bool e);
extern "C" void CbFuncGNX();

struct MdlCacheVtblGNX
{
    u8 _pad00[0x08];
    void* (*GetModel)(void* pSelf, s32 nIdx);
    u8 _pad10[0x08];
    void (*Release)(void* pSelf, void* pModel);
    u8 _pad20[0xd8];
    void* (*GetStudioHdr)(void* pSelf, void* pModel);
};

struct JobVtblGNX
{
    void* (*Alloc)(void* pQueue, u32 nSize, u32 nAlign);
    void (*Submit)(void* pQueue, u32 nSize);
};

extern MdlCacheVtblGNX** g_ppMdlCacheGNX;
extern u8 g_Crit1GNX;
extern u8 g_LockCountGNX[256];
extern u8 g_JobQueue1GNX;
extern u8 g_JobQueue2GNX;
extern JobVtblGNX* g_pJobVtbl1GNX;
extern JobVtblGNX* g_pJobVtbl2GNX;
extern void* g_pJobFn1GNX;
extern void* g_pJobFn2GNX;
extern const char* g_pszTableGNX[];
extern const char* g_pszTableEndGNX[];
extern u8 g_TlsBaseGNX[];
extern u8 g_ColCritGNX;
extern u8 g_ColPoolGNX;
extern void** g_ppEntLocksGNX;
extern u8 g_FindCritGNX;
extern void* g_pFindListGNX[];
extern s64 g_nFindCountGNX;
extern u8 g_bPoolInitGNX;
extern void* g_pPoolPtrGNX;
extern void* g_pRemoveQueueGNX;
extern u8 g_RemoveListGNX;
extern u8 g_bNoQueue1GNX;
extern u8 g_bNoQueue2GNX;
extern void* g_pPhysCleanupGNX;
extern void* g_pOpVtblGNX;
extern void* g_pGlobalRegGNX;
extern u32 g_nBlockCapGNX;
extern u16 g_wBlockMagicGNX;
extern u32 g_nMaxByKindGNX[256];
extern void* g_pBlockPtrGNX;
extern void* g_pBlockTailGNX;

extern "C" {
extern void* (*g_pfnJobAllocGNX)(void* pQueue, u32 nSize, u32 nAlign);
extern void (*g_pfnJobSubmitGNX)(u32 nSize);
extern void* (*g_pfnAllocTagGNX)(u32 nSize, u8 nTag);
}

struct HandleSlotGNX
{
    void* m_pEnt;           // +0x00
    u32 m_nSerial;          // +0x08
    u32 _pad0c;
    HandleSlotGNX* m_pNext; // +0x10
    HandleSlotGNX* m_pPrev; // +0x18
    u8 _pad20[0x10];
}; // 0x30

struct EntListVtblGNX
{
    u8 _pad00[0x08];
    void (*OnAdd)(void* pSelf, void* pEnt, u32* pHandle);
    void (*OnRemove)(void* pSelf, void* pEnt, u32* pHandle);
};

struct EntListGNX
{
    EntListVtblGNX* vftable;    // +0x00
    HandleSlotGNX m_Slots[0x10000]; // +0x08
    HandleSlotGNX* m_pHead1;    // +0x300008
    HandleSlotGNX* m_pTail1;    // +0x300010
    HandleSlotGNX* m_pHead2;    // +0x300018
    HandleSlotGNX* m_pTail2;    // +0x300020
};

extern EntListGNX g_EntListGNX;

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b718a0 (51B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b00b70 (110B)
// ---------------------------------------------------------------------------
struct Job18GNX
{
    void* fn;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};

struct JobRingGNX
{
    u8 _pad00[0x08];
    u8* m_pBase;
    u32 m_nOffset;
};

// @decomp va=0x140b00b70 symbol=Job18_EnqueueGNX status=cleaned name=Job18_EnqueueGNX subsys=particles
void Job18_EnqueueGNX(void* /*pSelf*/, s32 a, s32 b, s32 c, s32 d)
{
    JobRingGNX* pRing = (JobRingGNX*)g_pfnJobAllocGNX(&g_JobQueue1GNX, 0x18, 7);
    Job18GNX* pJob = (Job18GNX*)(pRing->m_pBase + pRing->m_nOffset);
    pJob->fn = (void*)JobFn1GNX;
    pJob->d = d;
    pJob->a = a;
    pJob->b = b;
    pJob->c = c;
    g_pfnJobSubmitGNX(0x18);
}

// ---------------------------------------------------------------------------
// 0x140b00be0 (129B)
// ---------------------------------------------------------------------------
struct Job28GNX
{
    void* fn;
    void* a;
    u64 b;
    void* c;
    u64 de;
};


// ---------------------------------------------------------------------------
// 0x140b47a30 (159B)
// ---------------------------------------------------------------------------
struct MdlHdrGNX
{
    u8 _pad00[0x0e];
    u16 m_nSeqOfs;          // +0x0e
    u8 _pad10[0x04];
    s16 m_nSeqIdx[1];       // +0x14
};

struct MdlEntGNX
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
};

struct MdlWrapGNX
{
    MdlEntGNX* m_pEnt;      // +0x00
    MdlHdrGNX* m_pHdr;      // +0x08
};


// ---------------------------------------------------------------------------
// 0x140b86e20 (220B)
// ---------------------------------------------------------------------------
struct HandleEntVtblGNX
{
    void (*SetHandle)(void* pSelf, const u32* pHandle);
};

// @decomp va=0x140b86e20 symbol=EntList_AddAtSlotGNX status=cleaned name=EntList_AddAtSlotGNX subsys=particles
u32* EntList_AddAtSlotGNX(void* /*pSelf*/, u32* pOut, void* pEnt, s32 nSlot)
{
    HandleSlotGNX* pInfo = &g_EntListGNX.m_Slots[nSlot];
    pInfo->m_pEnt = pEnt;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            g_EntListGNX.m_pHead1 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            g_EntListGNX.m_pTail1 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    pInfo->m_pPrev = nullptr;
    pInfo->m_pNext = g_EntListGNX.m_pTail1;
    g_EntListGNX.m_pTail1 = pInfo;
    if (!pInfo->m_pNext)
        g_EntListGNX.m_pHead1 = pInfo;
    else
        pInfo->m_pNext->m_pPrev = pInfo;

    *pOut = (pInfo->m_nSerial << 16) | (u32)nSlot;
    (*(HandleEntVtblGNX**)pEnt)->SetHandle(pEnt, pOut);
    u32 h = *pOut;
    g_EntListGNX.vftable->OnAdd(&g_EntListGNX, pEnt, &h);
    return pOut;
}

// ---------------------------------------------------------------------------
// 0x140b86f00 (324B)
// ---------------------------------------------------------------------------
// @decomp va=0x140b86f00 symbol=EntList_RemoveSlotGNX status=cleaned name=EntList_RemoveSlotGNX subsys=particles
void EntList_RemoveSlotGNX(EntListGNX* pList, s32 nSlot)
{
    HandleSlotGNX* pInfo = &pList->m_Slots[nSlot];
    void* pEnt = pInfo->m_pEnt;
    if (!pEnt)
        return;

    u32 h = 0xFFFFFFFFu;
    (*(HandleEntVtblGNX**)pEnt)->SetHandle(pEnt, &h);
    h = (pInfo->m_nSerial << 16) | (u32)nSlot;
    pList->vftable->OnRemove(pList, pInfo->m_pEnt, &h);
    pInfo->m_pEnt = nullptr;
    pInfo->m_nSerial = (pInfo->m_nSerial + 1) & 0x3fffu;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead1 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail1 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    if (nSlot < 0x6000)
        return;

    if (pInfo->m_pNext != pInfo)
    {
        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            pList->m_pHead2 = pInfo->m_pPrev;
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            pList->m_pTail2 = pInfo->m_pNext;
        pInfo->m_pPrev = pInfo;
        pInfo->m_pNext = pInfo;
    }

    pInfo->m_pPrev = nullptr;
    pInfo->m_pNext = pList->m_pTail2;
    pList->m_pTail2 = pInfo;
    if (!pInfo->m_pNext)
        pList->m_pHead2 = pInfo;
    else
        pInfo->m_pNext->m_pPrev = pInfo;
}

// ---------------------------------------------------------------------------
// 0x140b51de0 (262B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b87050 (174B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bd6260 (192B)
// ---------------------------------------------------------------------------
struct RemoveVtblGNX
{
    u8 _pad00[0x68];
    void (*Release)(void* pSelf, s32 nFlag);
};

struct RemoveSysVtblGNX
{
    u8 _pad00[0x20];
    void (*Remove)(void* pSelf, void* pEnt);
};

struct RemoveEntGNX
{
    RemoveVtblGNX* vftable;
    u8 _pad08[0x228];
    u32 m_fFlags;           // +0x230
};

struct PoolHdrGNX
{
    void* a;
    void* b;
};

extern RemoveSysVtblGNX* g_pSys1GNX;
extern RemoveSysVtblGNX** g_ppSys2GNX;
extern PoolHdrGNX* g_pPoolHdrGNX;


// ---------------------------------------------------------------------------
// 0x140afcb40 (206B)
// ---------------------------------------------------------------------------
struct SubObjGNX
{
    RemoveVtblGNX* vftable;
    u8 m_bStatic;           // +0x08
    u8 _pad09[0x07];
}; // 0x10

struct OpObjGNX
{
    void* vftable;          // +0x00
    u8 _pad08[0xa8];
    u8 m_SubB0[0x88];       // +0xb0
    SubObjGNX m_Arr138[4];  // +0x138
    SubObjGNX m_Arr178[4];  // +0x178
};


// ---------------------------------------------------------------------------
// 0x140af9910 (82B)
// ---------------------------------------------------------------------------
struct RegObjGNX
{
    u8 _pad00[0x08];
    s32 m_nId;              // +0x08
};


// ---------------------------------------------------------------------------
// 0x140b1c900 (107B)
// ---------------------------------------------------------------------------
struct SpinTblGNX
{
    u8 _pad00[0x20];
    u8 m_Map20[0x60];       // +0x20
    volatile s32 m_nLock;   // +0x80
    u32 m_nOwner;           // +0x84
};


// ---------------------------------------------------------------------------
// 0x140b3d1b0 (114B) CActivityDataOps::vfunc_0
// ---------------------------------------------------------------------------
struct DataOpsWriterVtblGNX
{
    u8 _pad00[0x60];
    void (*WriteInt)(void* pSelf, const s32* pVal, s32 nCount);
    u8 _pad68[0x48];
    void (*WriteStr)(void* pSelf, const char* pszStr);
};

// @decomp va=0x140b3d1b0 symbol=ActivityDataOps_SaveGNX status=cleaned name=ActivityDataOps_SaveGNX subsys=particles
void ActivityDataOps_SaveGNX(void* /*pSelf*/, s32** ppAct, DataOpsWriterVtblGNX** ppWriter)
{
    const char* pszName = GetActNameGNX(**ppAct);
    if (!pszName)
        pszName = GetActNameGNX(0);
    s32 nLen = (s32)strlen(pszName);
    s32 nHeader = (nLen + 1) | 0x80800000;
    (*ppWriter)->WriteInt(ppWriter, &nHeader, 1);
    (*ppWriter)->WriteStr(ppWriter, pszName);
}

// ---------------------------------------------------------------------------
// 0x140bcf770 (165B)
// ---------------------------------------------------------------------------
struct TraceFilterEntVtblGNX
{
    u8 _pad00[0x230];
    bool (*V230)(void* pSelf);
    u8 _pad238[0x60];
    void* (*V298)(void* pSelf);
    u8 _pad2A0[0x48];
    bool (*V2E8)(void* pSelf);
};

struct TraceFilterEntGNX
{
    TraceFilterEntVtblGNX* vftable;
    u8 _pad08[0x398];
    u32 m_hOwner;           // +0x3a0
};

struct TraceFilterGNX
{
    u8 _pad00[0x18];
    TraceFilterEntGNX* m_pEnt; // +0x18
    s32 m_nGroup;              // +0x20
};

__forceinline TraceFilterEntGNX* ResolveFilterEntGNX(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    HandleSlotGNX* info = &g_EntListGNX.m_Slots[h & 0xFFFFu];
    if (info->m_nSerial == (h >> 16))
        return (TraceFilterEntGNX*)info->m_pEnt;
    return nullptr;
}


// ---------------------------------------------------------------------------
// 0x140bb5ee0 (173B)
// ---------------------------------------------------------------------------
struct CmdLineVtblGNX
{
    u8 _pad00[0x2d8];
    const char* (*GetName)(void* pSelf);
    const char* (*GetParam)(void* pSelf, const char* pszKey);
};

struct DebugModeGNX
{
    u8 _pad00[0x6c];
    s32 m_bVerbose;         // +0x6c
};

extern CmdLineVtblGNX** g_ppCmdLineGNX;
extern DebugModeGNX* g_pDebugModeGNX;


// ---------------------------------------------------------------------------
// 0x140bb5e10 (200B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b5f1a0 (204B)
// ---------------------------------------------------------------------------
struct HitboxSetGNX
{
    s32 m_nNameOfs;         // +0x00
    s32 m_nNumHitboxes;     // +0x04
    s32 m_nHitboxOfs;       // +0x08
}; // 0x0c

struct StudioHdrHBGNX
{
    u8 _pad00[0xb0];
    s32 m_nNumSets;         // +0xb0
    s32 m_nSetOfs;          // +0xb4
};


} // extern "C"
} // namespace detail_particles_gold_noxmm1

// --- particles_gold_noxmm2 ---
namespace detail_particles_gold_noxmm2
{
// Clean low-call pure-integer particle, entity, tree, and Squirrel helpers.


extern "C" void WarnGN2(const char* fmt, ...);
extern "C" s32 StrCmpGN2(const char* a, const char* b);
extern "C" void DtorNodeGN2(void* pNode);
extern "C" void FreeSizedGN2(void* pMem, size_t nBytes);
extern "C" void* GetListHeadGN2(void* pSys, void* pEnt);
extern "C" void OnUnlinkGN2(void* pEnt, void* pOther);
extern "C" void ClearListGN2(void* pEnt, s32 nZero);
extern "C" s32 DispatchHashGN2(s32 nA, u32 nTag, s32 nZero);
extern "C" s32 ThrowErrGN2(void* pVM, const char* pszMsg);
extern "C" void ResizeVecGN2(void* pVec, s32 nSize, const void* pFill);
extern "C" void AfterResizeGN2(void* pArr);
extern "C" void GetCPPosGN2(void* pCtx, s32 nCP, bool bFlag, f32* pOut);
extern "C" void DirToAnglesGN2(const f32* pDir, f32* pAng, f32* pOther);
extern "C" void SetCPTransformGN2(void* pCtx, s32 nCP, const f32* pPos, const f32* pAng, const f32* pOther);
extern "C" u16 MapFindGN2(void* pMap, const void* pKey);
extern "C" void* MapElemGN2(void* pMap, u16 nIdx);
extern "C" void MapUnlinkGN2(void* pMap, u16 nIdx);
extern "C" void FreeEntryGN2(void* pEntry);
extern "C" s32 FindEntryGN2(void* pThis, const char* pszName);
extern "C" const char* AllocSymGN2(void* pTbl, const char* pszName);
extern "C" void GrowVecGN2(void* pVec, s32 nCount);
extern "C" u8 CheckEntFlagGN2(void* pEnt, s32 nZero);
extern "C" void NotifyEntGN2(void* pTarget, void* pSrc, void* pSrc2, s32 nFlags);
extern "C" s32 LookupIntKeyGN2(void* pKey, u8* pOutFlag);
extern "C" void GetIntFieldGN2(void* pEnt, void* pKey, s32 nIdx, s32* pOut);
extern "C" void GetDefaultIntGN2(void* pKey, s32 nIdx, s32* pOut);
extern "C" void SQCheckArgsGN2(void* pVM, s32 nIdx);
extern "C" void SQToStringGN2(void* pVM, s32 nIdx, void* pOut);
extern "C" void SQSprintfGN2(void* pVM, const char* pszFmt, const char* pszCat, const char* pszStr);
extern "C" void* FindByNameGN2(void* pPlayer, const char* pszName, void* pPrev);
extern "C" void RemoveByNameGN2(const char* pszEmpty, s32 nZero, void* pEnt, s32 nZero2);
extern "C" void GetFieldExGN2(void* pEnt, s32 nId, void* pOutA, void* pOutB);

struct EntInfoGN2
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

struct GlobalsGN2
{
    u8 _pad00[0x10];
    s32 curtime_bits;       // +0x10
    u8 _pad14[0x20];
    s32 maxClients;         // +0x34
    u8 _pad38[0x40];
    u8* m_pSlots;           // +0x78
};

struct DispatchVtblGN2
{
    void (*SetHash)(void* pSelf, s32 nHash);
    u8 _pad08[0x10];
    s32 (*Run)(void* pSelf, s32 nZero, s32 nArg);
};

extern EntInfoGN2 g_EntListGN2[];
extern GlobalsGN2* g_pGlobalsGN2;
extern s32 g_nClientIdxGN2;
extern void* g_pSys1GN2;
extern void* g_pSys2GN2;
extern DispatchVtblGN2** g_ppDispAGN2;
extern DispatchVtblGN2* g_pDispBGN2;
extern u8 g_SymTableGN2;
extern const char g_szEmptyGN2[];

__forceinline void* ResolveHandleGN2(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfoGN2* info = &g_EntListGN2[h & 0xFFFFu];
    if (info->m_nSerial == (h >> 16))
        return info->m_pEntity;
    return nullptr;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b2a320 (94B) std::_Tree::_Erase (node size 0x78)
// ---------------------------------------------------------------------------
struct TreeNode78GN2
{
    TreeNode78GN2* left;    // +0x00
    TreeNode78GN2* parent;  // +0x08
    TreeNode78GN2* right;   // +0x10
    u8 color;               // +0x18
    u8 isNil;               // +0x19
    u8 _pad1a[0x0e];
    u8 data[0x50];          // +0x28
}; // 0x78

// @decomp va=0x140b2a320 symbol=Tree78_EraseSubtreeGN2 status=cleaned name=Tree78_EraseSubtreeGN2 subsys=particles
void Tree78_EraseSubtreeGN2(void* pTree, TreeNode78GN2* pNode)
{
    for (TreeNode78GN2* pCur = pNode; !pCur->isNil; pNode = pCur)
    {
        Tree78_EraseSubtreeGN2(pTree, pCur->right);
        pCur = pCur->left;
        DtorNodeGN2(pNode->data);
        FreeSizedGN2(pNode, 0x78);
    }
}

// ---------------------------------------------------------------------------
// 0x140b202e0 (96B)
// ---------------------------------------------------------------------------
struct SQObjGN2
{
    u32 type;
    u32 pad;
    void* val;
}; // 0x10

struct SQVMGN2
{
    u8 _pad00[0x54];
    s32 m_nStackBaseIdx;    // +0x54
    SQObjGN2* m_pStackBase; // +0x58
    struct {
        u8 _pad00[0x4388];
        void (*m_pPrint)(void* pVM, const char* fmt, const char* s);
    }* m_pSS;               // +0x60
    u8 _pad68[0x10];
    s32 m_nTop;             // +0x78
    u8 _pad7c[0x0c];
    SQObjGN2* m_pStack;     // +0x88
};

extern const SQObjGN2 g_NullObjGN2;

// @decomp va=0x140b202e0 symbol=SQVM_ArrayResizeGN2 status=cleaned name=SQVM_ArrayResizeGN2 subsys=particles
s32 SQVM_ArrayResizeGN2(SQVMGN2* pVM)
{
    SQObjGN2* pBase = pVM->m_pStackBase;
    void* pArr = pBase[0].val;
    s32 nNewSize = *(s32*)&pBase[1].val;
    if (nNewSize < 0)
    {
        ThrowErrGN2(pVM, "Cannot resize to negative size");
        return -1;
    }
    const SQObjGN2* pFill = (pVM->m_nTop - pVM->m_nStackBaseIdx > 2) ? &pBase[2] : &g_NullObjGN2;
    ResizeVecGN2((u8*)pArr + 0x40, nNewSize, pFill);
    AfterResizeGN2(pArr);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x140ae16d0 (97B) C_OP_SetCPOrientationToDirection::vfunc_14
// ---------------------------------------------------------------------------
struct SetCPDirOpGN2
{
    u8 _pad00[0x70];
    s32 m_nInputCP;         // +0x70
    s32 m_nOutputCP;        // +0x74
};


// ---------------------------------------------------------------------------
// 0x140b80380 (100B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b40460 (238B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bd4f80 (150B) CPhysSaveRestoreBlockHandler::vfunc_1
// ---------------------------------------------------------------------------
struct MapNodeGN2
{
    u16 left;               // +0x00
    u16 right;              // +0x02
    u8 _pad04[0x0c];
    void* pEntry;           // +0x10
}; // 0x18

struct SaveMapGN2
{
    u8 _pad00[0x30];
    u8 m_Map[0x08];         // +0x30
    MapNodeGN2* m_pNodes;   // +0x38
    u8 _pad40[0x12];
    u16 m_nCount;           // +0x52
    u16 m_nFreeHead;        // +0x54
};


// ---------------------------------------------------------------------------
// 0x140bccb00 (221B)
// ---------------------------------------------------------------------------
struct LinkNodeGN2
{
    u32 m_hEnt;             // +0x00
    u32 _pad04;
    LinkNodeGN2* m_pNext;   // +0x08
};

struct LinkSysVtblGN2
{
    u8 _pad00[0x08];
    LinkNodeGN2* (*GetList)(void* pSelf, void* pEnt);
};

struct LinkEntGN2
{
    u8 _pad00[0x22c];
    u32 m_fFlags;           // +0x22c
};

extern LinkSysVtblGN2** g_ppLinkSysGN2;
extern LinkNodeGN2* g_pFreeNodesGN2;
extern s32 g_nFreeCount1GN2;
extern s32 g_nFreeCount2GN2;


// ---------------------------------------------------------------------------
// 0x140b68420 (259B)
// ---------------------------------------------------------------------------
struct RefChgVtblGN2
{
    void (*Change)(void* pSelf, void* pField);
};

struct RefTargetGN2
{
    struct {
        u8 _pad00[0x2e8];
        bool (*IsRefCounted)(void* pSelf);
    }* vftable;             // +0x00
    u32 m_hSelf;            // +0x08
    u8 _pad0c[0x5a84];
    RefChgVtblGN2* m_pChg;  // +0x5a90
    u8 _pad5a98[0x1f4];
    s32 m_nRefCount;        // +0x5c8c
};

struct RefHolderGN2
{
    u8 _pad00[0x2558];
    u32 m_hTarget;          // +0x2558
};


// ---------------------------------------------------------------------------
// 0x140b544e0 (262B)
// ---------------------------------------------------------------------------
struct SlotTableGN2
{
    u8 _pad00[0x08];
    u32 m_hGroup1[9];       // +0x08
    u32 m_hGroup2[6];       // +0x2c
};


// ---------------------------------------------------------------------------
// 0x140b5cd50 (163B)
// ---------------------------------------------------------------------------
struct StrEntryGN2
{
    u64 a;
    u8 b[8];
    const char* pszSym;     // +0x10
    u64 c;
}; // 0x20

struct StrVecHolderGN2
{
    u8 _pad00[0x98];
    StrEntryGN2* m_pMem;    // +0x98
    u8 _padA0[0x10];
    s32 m_Size;             // +0xb0
};


// ---------------------------------------------------------------------------
// 0x140be7e40 (168B)
// ---------------------------------------------------------------------------
struct NotifyTargetVtblGN2
{
    u8 _pad00[0x310];
    bool (*V310)(void* pSelf);
    u8 _pad318[0x08];
    bool (*V320)(void* pSelf);
};

struct NotifyTargetGN2
{
    NotifyTargetVtblGN2* vftable;
    u8 _pad08[0x61c];
    u32 m_fFlags624;        // +0x624
};

struct NotifySrcGN2
{
    u8 _pad00[0x5a90];
    RefChgVtblGN2* m_pChg;  // +0x5a90
    u8 _pad5a98[0x318];
    u8 m_b5DB0;             // +0x5db0
};


// ---------------------------------------------------------------------------
// 0x140bfa650 (178B)
// ---------------------------------------------------------------------------
struct KeyEntGN2
{
    u8 _pad00[0x7a80];
    u32 m_hA;               // +0x7a80
    u32 m_hB;               // +0x7a84
};


// ---------------------------------------------------------------------------
// 0x140bc1810 (187B)
// ---------------------------------------------------------------------------
struct CmdArgsGN2
{
    u8 _pad00[0x04];
    s32 m_nArgc;            // +0x04
    u8 _pad08[0x410];
    const char* m_ppArgv[1]; // +0x418
};

struct PlayerStateGN2
{
    u8 _pad00[0x6300];
    s32 m_nState;           // +0x6300
};


// ---------------------------------------------------------------------------
// 0x140bfcd70 (344B)
// ---------------------------------------------------------------------------
struct StateHolderVtblGN2
{
    u8 _pad00[0x1b0];
    s32 (*GetIdByName)(void* pSelf, const char* pszName);
    bool (*HasCustomId)(void* pSelf);
};

struct StateHolderGN2
{
    StateHolderVtblGN2* vftable;
    u8 _pad08[0x11fc];
    s32 m_nCustomId;        // +0x1204
};

struct TrackerGN2
{
    u8 _pad00[0x5e44];
    s32 m_nSrc[6];          // +0x5e44
    u8 _pad5e5c[0xa34];
    u32 m_hTarget;          // +0x6890
    u8 _pad6894[0x14];
    s32 m_nFallbackId;      // +0x68a8
    u8 _pad68ac[0x14];
    s32 m_nHasFallback;     // +0x68c0
    u8 _pad68c4[0x0c];
    s32 m_nVersion;         // +0x68d0
    s32 m_nCachedVersion;   // +0x68d4
    u8 _pad68d8[0x04];
    u8 m_OutA[0x0c];        // +0x68dc
    u8 m_OutB[0x0c];        // +0x68e8
    s32 m_nTimeBits;        // +0x68f4
    s32 m_nDst[6];          // +0x68f8
};


} // extern "C"
} // namespace detail_particles_gold_noxmm2

// --- particles_noxmm1 ---
namespace detail_particles_noxmm1
{
// Clean pure-integer functions: SQ GC marks, containers, STL trees, and particle helpers.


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
} // namespace detail_particles_noxmm1

// --- particles_purge1 ---
namespace detail_particles_purge1
{
// CUtlMemory/CUtlVector purge, destructor, allocator, and factory helpers.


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
} // namespace detail_particles_purge1

// --- particles_int_sweep1 ---
namespace detail_particles_int_sweep1
{
// Clean integer particle, entity-handle, and helper functions.


extern "C" void ErrorIS1(const char* fmt, ...);
extern "C" int Q_stricmpIS1(const char* a, const char* b);
extern "C" void* MemMoveIS1(void* dst, const void* src, size_t n);
extern "C" void FreeListCleanupIS1(void* pObj, void* pEnt);
extern "C" u8 HelperB550F0IS1(void* pEnt);
extern "C" u8 HelperB51F80IS1(void* pSub, void* pEnt);
extern "C" void* HelperFB3590IS1(void* p);
extern "C" void HelperDD6D40IS1(void* pPlayer, void* pRes, s32 flag);
extern "C" void* Helper1056980IS1(void* pCtx, const void* pKey, void* pTable);
extern "C" void HelperB38AC0IS1(void* pObj, void* pArg);
extern "C" u8 Helper3DE1A0IS1(void* pMgr, void* pNode, void* pField);
extern "C" void* HelperFD89F0IS1(void* pEnt);
extern "C" void HelperAA6540IS1(void* pObj);
extern "C" void HelperAA6BA0IS1(void* pGlobal, void** ppArg);
extern "C" void HelperF629A0IS1(void* p);
extern "C" s32 HelperF65700IS1(void* pObj, void* pBuf);
extern "C" void HelperD00F10IS1(void* pObj);

struct EntInfoIS1
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

extern EntInfoIS1 g_EntListIS1[];

__forceinline void* ResolveHandleIS1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    if (g_EntListIS1[idx].m_nSerial == (h >> 16))
        return g_EntListIS1[idx].m_pEntity;
    return nullptr;
}

__forceinline void* ResolveHandleRawIS1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    if (g_EntListIS1[idx].m_nSerial == (h >> 16))
        return g_EntListIS1[idx].m_pEntity;
    return nullptr;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140bf25c0 (169B)
// ---------------------------------------------------------------------------
struct WeaponHolderIS1
{
    u8 _pad00[0x1690];
    u32 m_hWeapons[9];    // +0x1690
    u8 _pad16b4[0x38];
    s8 m_nSlotMap[1];     // +0x16ec
};


// ---------------------------------------------------------------------------
// 0x140b74ff0 (146B)
// ---------------------------------------------------------------------------
struct DirtyNodeIS1
{
    u8 _pad00[0x2f];
    u8 m_bActive;        // +0x2f
    u8 _pad30[0x02];
    volatile s16 m_nIdx; // +0x32
};

struct DirtyTrackerIS1
{
    u8 _pad00[0x10400];
    u16 m_nFlags[1];      // +0x10400
    u8 _pad10402[0x81fe];
    u32 m_nStackIdx[1];   // +0x18600 (0x6180 * 4)
    u8 _pad18604[0x1c];
    volatile u16 m_nStackFlags[1]; // +0x18620
};

extern DirtyTrackerIS1 g_DirtyTrackerIS1;
extern volatile s16 g_DirtyGlobalFlagsIS1;
extern s32 g_DirtyStackDepthIS1;


// ---------------------------------------------------------------------------
// 0x140bcf5d0 (108B) JustThisEntityTraceFilter::vfunc_1
// ---------------------------------------------------------------------------
struct TraceEntIS1
{
    u8 _pad00[0x08];
    u32 m_hSelf;        // +0x08
    u8 _pad0c[0x304];
    u32 m_hParent;      // +0x310
};

struct JustThisEntityTraceFilterIS1
{
    void* vftable;
    u8 _pad08[0x08];
    TraceEntIS1* m_pTarget; // +0x10
};


// ---------------------------------------------------------------------------
// 0x140f406f0 (99B)
// ---------------------------------------------------------------------------
struct ListItemIS1
{
    u8 _pad00[0x28];
    ListItemIS1* prev;  // +0x28
    ListItemIS1* next;  // +0x30
}; // 0x38

struct ListArrayIS1
{
    ListItemIS1* items; // +0x00
    u8 _pad08[0x10];
    s32 count;          // +0x18
};

// @decomp va=0x140f406f0 symbol=ListArray_UnlinkAllIS1 status=cleaned name=ListArray_UnlinkAllIS1 subsys=particles
void ListArray_UnlinkAllIS1(ListArrayIS1* pArr)
{
    for (s32 i = pArr->count - 1; i >= 0; --i)
    {
        ListItemIS1* pItem = &pArr->items[i];
        if (pItem->prev)
            pItem->prev->next = pItem->next;
        if (pItem->next)
            pItem->next->prev = pItem->prev;
    }
    pArr->count = 0;
}

// ---------------------------------------------------------------------------
// 0x140b61dd0 (94B)
// ---------------------------------------------------------------------------
struct FlagEntIS1
{
    u8 _pad00[0xd8];
    u32 m_fFlags;       // +0xd8
    u8 _padDC[0x234];
    u32 m_hParent;      // +0x310
    u8 _pad314[0x3c];
    u32 m_fFlags2;      // +0x350
};


// ---------------------------------------------------------------------------
// 0x140bd4330 (94B)
// ---------------------------------------------------------------------------
struct SlotEntryIS1
{
    u32 a;              // +0x00 (-0x38)
    u16 b;              // +0x04 (-0x34)
    u16 pad06;          // +0x06
    u64 c;              // +0x08 (-0x30)
    u32 d;              // +0x10 (-0x28)
    u64 e;              // +0x14 (-0x24) (unaligned? wait: offset -0x24 from +0x38)
};

struct RawSlotEntryIS1
{
    u8 raw[0x48];
};

struct SlotContainerIS1
{
    u8 _pad00[0x780];
    s32 count;          // +0x780
    u8 _pad784[0x04];
    RawSlotEntryIS1 entries[1]; // +0x788
};


// ---------------------------------------------------------------------------
// 0x140f63170 (78B)
// ---------------------------------------------------------------------------
struct NetObjInnerIS1
{
    void** m_ppVal;
};

struct NetObjIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;           // +0x58
    u8 _pad5a[0x35e];
    struct {
        u8 _pad00[0x08];
        NetObjInnerIS1* p;  // +0x08
    }* m_pOwner;            // +0x3b8
};

struct GlobalContextIS1
{
    u8 _pad00[0x10];
    void* m_pActive;        // +0x10
};

extern GlobalContextIS1* g_pContextIS1;
extern volatile s64 g_DirtyBitsetIS1[];


// ---------------------------------------------------------------------------
// 0x140b562e9 (50B)
// ---------------------------------------------------------------------------
struct EntFlagsIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;       // +0x58
};

struct ServerStateIS1
{
    u8 _pad00[0x78];
    u8* m_pSlots;       // +0x78
};

struct TargetObjIS1
{
    u8 _pad00[0x17fc];
    u32 m_nValue;       // +0x17fc
};

extern ServerStateIS1* g_pServerStateIS1;


// ---------------------------------------------------------------------------
// 0x140b6ced0 (209B)
// ---------------------------------------------------------------------------
struct EntWithOwnerIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;       // +0x58
    u8 _pad5a[0x36];
    u32 m_nFlags;       // +0x90
    u8 _pad94[0x30c];
    u32 m_hOwner;       // +0x3a0
};

struct OwnerVTableIS1
{
    u8 _pad00[0x2e8];
    bool (*IsValid)(void* pSelf);
};


// ---------------------------------------------------------------------------
// 0x140b548e0 (172B)
// ---------------------------------------------------------------------------
struct WeaponTypeInfoIS1
{
    u8 _pad00[0x264];
    s32 m_nCategory;    // +0x264
};

struct WeaponEntryIS1
{
    u8 _pad00[0x10];
    WeaponTypeInfoIS1* m_pInfo; // +0x10
}; // 0x18

extern WeaponEntryIS1* g_WeaponTableIS1;

struct WeaponEntIS1
{
    u8 _pad00[0x2948];
    u16 m_nWeaponId;    // +0x2948
};

struct HolderVTableIS1
{
    u8 _pad00[0xa18];
    bool (*CanSelect)(void* pSelf, void* pWpn, s32 flag);
};


// ---------------------------------------------------------------------------
// 0x140bcc5a0 (126B)
// ---------------------------------------------------------------------------
extern "C" void FreeLinkNodeIS1(void* pNode);

struct LinkNodeIS1
{
    u32 m_hEnt;         // +0x00
    u8 _pad04[0x04];
    u8 m_nFlags;        // +0x08
    u8 _pad09[0x07];
    LinkNodeIS1* prev;  // +0x10
    LinkNodeIS1* next;  // +0x18
};

struct LinkCbVTableIS1
{
    u8 _pad00[0x418];
    void (*OnUnlink)(void* pSelf, void* pEnt);
};


// ---------------------------------------------------------------------------
// 0x140b55660 (124B)
// ---------------------------------------------------------------------------
struct InventoryIS1
{
    u8 _pad00[0x44];
    u32 m_hActive;      // +0x44
    u32 m_hTarget;      // +0x48
};

struct TargetEntIS1
{
    u8 _pad00[0x2750];
    s32 m_nState;       // +0x2750
};

struct InvVTableIS1
{
    u8 _pad00[0xa60];
    InventoryIS1* (*GetInventory)(void* pSelf);
};


// ---------------------------------------------------------------------------
// 0x140b53310 (121B)
// ---------------------------------------------------------------------------
struct InvSlotsIS1
{
    u8 _pad00[0x08];
    u32 m_hSlots[9];    // +0x08
};

struct HolderSlotsIS1
{
    struct {
        u8 _pad00[0xa60];
        InvSlotsIS1* (*GetInv)(void* pSelf);
    }* vftable;
    u8 _pad08[0x16d0];
    s8 m_nActiveSlots[2]; // +0x16d8
};


// ---------------------------------------------------------------------------
// 0x140b47730 (111B)
// ---------------------------------------------------------------------------
struct StateSubVTableIS1
{
    void (*Change)(void* pSelf, s32* pVal);
};

struct StateEntIS1
{
    u8 _pad00[0x310];
    u32 m_hParent;      // +0x310
    u8 _pad314[0xb24];
    StateSubVTableIS1* m_pSubVtbl; // +0xe38 (0xeb4 - 0x7c)
    u8 _padE40[0x74];
    s32 m_nState;       // +0xeb4
};


// ---------------------------------------------------------------------------
// 0x140bf4690 (99B)
// ---------------------------------------------------------------------------
struct TargetHolderIS1
{
    u8 _pad00[0x6ef8];
    u32 m_hTarget;      // +0x6ef8
};

struct TargetFlagsIS1
{
    struct {
        u8 _pad00[0x230];
        bool (*IsAlive)(void* pSelf);
    }* vftable;
    u8 _pad08[0x64a0];
    u32 m_fFlags;       // +0x64a8
};


// ---------------------------------------------------------------------------
// 0x140b5d750 (247B)
// ---------------------------------------------------------------------------
struct HandleNodeIS1
{
    u32 m_hEnt;             // +0x00
    u32 _pad04;
    HandleNodeIS1* m_pNext; // +0x08
};

struct HandleListIS1
{
    s32 m_nCount;           // +0x00
    s32 _pad04;
    HandleNodeIS1* m_pHead; // +0x08
};

extern HandleListIS1* g_pHandleListIS1;
extern s32 g_nFreeNodesIS1;
extern HandleNodeIS1* g_pFreeHeadIS1;

struct EntWithListIS1
{
    u8 _pad00[0x3b8];
    void* m_pOwner;         // +0x3b8
};


// ---------------------------------------------------------------------------
// 0x140acdca0 (207B)
// ---------------------------------------------------------------------------
struct CPValIS1
{
    s32 x, y, z;
};

struct CPEntryIS1
{
    u8 _pad00[0x18];
    CPValIS1 m_Val;     // +0x18
    u8 _pad24[0x4c];
}; // 0x70

struct PCollectionIS1
{
    u8 _pad00[0x14c];
    s32 m_nMaxCP;               // +0x14c
    CPEntryIS1* m_pCPs;         // +0x150
    u8 _pad158[0x10];
    PCollectionIS1* m_pNext;    // +0x168
    u8 _pad170[0x30];
    PCollectionIS1* m_pChild;   // +0x1a0
    u8 _pad1a8[0x08];
    u16 m_nSlot;                // +0x1b0
    u8 _pad1b2[0x06];
    u64 m_nDirtyMask;           // +0x1b8
    u8 _pad1c0[0x28];
    s32 m_nHighestCP;           // +0x1e8
};


// ---------------------------------------------------------------------------
// 0x140f60260 (190B)
// ---------------------------------------------------------------------------
struct UpdateItemIS1
{
    void* m_pGroup;     // +0x00
    u8 _pad08[0x38];
    u32 m_fFlags;       // +0x40
    u8 _pad44[0xa8];
    f32 m_flAlpha;      // +0xec
};

struct UpdateGroupIS1
{
    u8 _pad00[0x40];
    s32 m_nCount;       // +0x40
    u8 _pad44[0x04];
    s32 m_nLock;        // +0x48
};

struct UpdateSlotIS1
{
    u8 _pad00[0x70];
    UpdateItemIS1* m_pItem; // +0x70
};

struct UpdateMgrIS1
{
    u8 _pad00[0x10];
    void* m_pDefaultGroup; // +0x10
    u8 _pad18[0x10];
    s32 m_nCount;          // +0x28
    u8 _pad2c[0x04];
    UpdateSlotIS1* m_pSlots[600]; // +0x30
};

extern UpdateMgrIS1* g_pUpdateMgrIS1;


// ---------------------------------------------------------------------------
// 0x140b141c0 (178B)
// ---------------------------------------------------------------------------
struct PFlagGlobalIS1
{
    u8 _pad00[0x6c];
    s32 m_bActive;      // +0x6c
};

extern PFlagGlobalIS1* g_pFlagGlobalIS1;

struct PCheckCollIS1
{
    u8 m_bBytes[0x40];      // +0x00
    u32 m_fFlags;           // +0x40
    u8 _pad44[0x18];
    s32 m_nCount;           // +0x5c
    u8 _pad60[0x108];
    PCheckCollIS1* m_pNext; // +0x168
    u8 _pad170[0x30];
    PCheckCollIS1* m_pChild;// +0x1a0
};


// ---------------------------------------------------------------------------
// 0x140bfd450 (171B)
// ---------------------------------------------------------------------------
struct StateCheckEntIS1
{
    u8 _pad00[0x310];
    u32 m_hParent;      // +0x310
    u8 _pad314[0xaac];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x5577];
    u32 m_hOther;       // +0x6338
    u8 _pad633c[0x5d8];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140b41eb0 (137B)
// ---------------------------------------------------------------------------
struct StudioHdrIS1
{
    u8 _pad00[0xb0];
    s32 m_nCount;       // +0xb0
    s32 m_nOffset;      // +0xb4
};

struct StudioEntry12IS1
{
    s32 m_nNameOfs;
    u32 _pad[2];
}; // 0xc

struct StudioWrapperIS1
{
    u8 _pad00[0x08];
    StudioHdrIS1* m_pHdr; // +0x08
};


// ---------------------------------------------------------------------------
// 0x140bf7340 (136B)
// ---------------------------------------------------------------------------
struct PlayerEntIS1
{
    u8 _pad00[0x6300];
    s32 m_nTeam;        // +0x6300
};

struct PlayerSlotsIS1
{
    u8 _pad00[0x3c040];
    PlayerEntIS1* m_pPlayers[1]; // +0x3c040
};

struct ServerGlobalsIS1
{
    u8 _pad00[0x34];
    s32 m_nMaxPlayers;  // +0x34
    u8 _pad38[0x40];
    PlayerSlotsIS1* m_pSlots; // +0x78
};

struct ResMsgIS1
{
    u8 _pad00[0x04];
    s32 m_nMode;        // +0x04
    u8 _pad08[0x410];
    void* m_pResKey;    // +0x418
};

extern s32 g_nLocalPlayerSlotIS1;
extern ServerGlobalsIS1* g_pSrvGlobalsIS1;


// ---------------------------------------------------------------------------
// 0x140b41b10 (126B)
// ---------------------------------------------------------------------------
struct StudioHdr16IS1
{
    u8 _pad00[0xec];
    s32 m_nCount;       // +0xec
    s32 m_nOffset;      // +0xf0
};

struct StudioEntry16IS1
{
    s32 m_nNameOfs;
    u32 _pad[3];
}; // 0x10

struct StudioWrapper16IS1
{
    u8 _pad00[0x08];
    StudioHdr16IS1* m_pHdr; // +0x08
};


// ---------------------------------------------------------------------------
// 0x140bc1340 (116B)
// ---------------------------------------------------------------------------
extern const char* g_pszNamesIS1[12]; // 0x918af5 - 0x918a9b = 0x5a (~11-12 entries)


// ---------------------------------------------------------------------------
// 0x140bd97e0 (113B)
// ---------------------------------------------------------------------------
extern u16 g_WordMapIS1[];

struct WordVecIS1
{
    u8 _pad00[0x1298];
    u16 m_Data[0x28];   // +0x1298
    s64 m_nCount;       // +0x12e8
};


// ---------------------------------------------------------------------------
// 0x140f40030 (111B)
// ---------------------------------------------------------------------------
struct DListNodeIS1
{
    u8 _pad00[0x30];
    DListNodeIS1* prev; // +0x30
    DListNodeIS1* next; // +0x38
};

struct DListMgrIS1
{
    u8 _pad00[0x18];
    DListNodeIS1* head; // +0x18
    DListNodeIS1* tail; // +0x20
    u8 _pad28[0x08];
    s64 count;          // +0x30
    u8 _pad38[0x08];
    u8 field40;         // +0x40
};


// ---------------------------------------------------------------------------
// 0x140bfd270 (109B)
// ---------------------------------------------------------------------------
struct StateCheck1EntIS1
{
    u8 _pad00[0xdc0];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x557b];
    u32 m_hOther;       // +0x633c
    u8 _pad6340[0x5d4];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140bfd390 (106B)
// ---------------------------------------------------------------------------
struct StateCheck3EntIS1
{
    u8 _pad00[0xdc0];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x5577];
    u32 m_hOther;       // +0x6338
    u8 _pad633c[0x5d8];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140bf2550 (97B)
// ---------------------------------------------------------------------------
struct SubWeaponHolderIS1
{
    u8 _pad00[0x1688];
    u8 m_SubObj;        // +0x1688
    u8 _pad1689[0x53];
    u32 m_hItems[1];    // +0x16dc
};


// ---------------------------------------------------------------------------
// 0x140bb5bb0 (96B)
// ---------------------------------------------------------------------------
extern s32 g_nTickIS1;
extern s32 g_HistoryGridIS1[100][161]; // 0xa1 = 161

// @decomp va=0x140bb5bb0 symbol=HistoryGrid_GetIS1 status=cleaned name=HistoryGrid_GetIS1 subsys=particles
s32 HistoryGrid_GetIS1(s32 nCol, s32 nAgo)
{
    if (nAgo < 0)
        ErrorIS1("Invalid howManyAgo: %i\n");
    u32 row = (u32)(g_nTickIS1 - nAgo + 100) % 100u;
    return g_HistoryGridIS1[row][nCol];
}

// ---------------------------------------------------------------------------
// 0x140b52e60 (93B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f6d300 (89B)
// ---------------------------------------------------------------------------
struct BatchItemIS1
{
    u8 _pad00[0x08];
    void* m_pObj;       // +0x08
    s32 m_nResult;      // +0x10
    u8 m_Buf[0x23c];    // +0x14 (stride 0x250)
};

struct BatchIS1
{
    s32 m_nCount;
    s32 _pad04;
    BatchItemIS1 m_Items[1];
};


// ---------------------------------------------------------------------------
// 0x140f62ba0 (83B)
// ---------------------------------------------------------------------------
struct GlobalPairIS1
{
    void* a;
    void* b;
};

extern GlobalPairIS1* g_pPairIS1;
extern u8 g_bFlag1IS1;
extern u8 g_bFlag2IS1;
extern u8 g_ListObjIS1;


// ---------------------------------------------------------------------------
// 0x140bb3ae0 (81B)
// ---------------------------------------------------------------------------
extern u8 g_LookupTableIS1;

struct RecordIS1
{
    u8 _pad00[0x36];
    u8 m_bFlag;         // +0x36
    u8 _pad37[0x25];
    u32 m_fMask;        // +0x5c
    u8 _pad60[0x14];
    u32 m_fFlags;       // +0x74
};


// ---------------------------------------------------------------------------
// 0x140f7fe10 (78B)
// ---------------------------------------------------------------------------
struct Vec3IS1 { u32 x, y, z; };

struct PhysicsInnerIS1
{
    u8 _pad00[0x230];
    u32 m_fFlags;       // +0x230
    u8 _pad234[0x1a8];
    Vec3IS1 m_vPos;     // +0x3dc
};

struct PhysicsHolderIS1
{
    u8 _pad00[0x1c0];
    PhysicsInnerIS1* m_pInner; // +0x1c0
};


// ---------------------------------------------------------------------------
// 0x140bf5480 (75B)
// ---------------------------------------------------------------------------
struct Ent67D4IS1
{
    u8 _pad00[0x67d4];
    u32 m_hTarget;      // +0x67d4
};


// ---------------------------------------------------------------------------
// 0x140bb3550 (73B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb3770 (73B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb33a0 (71B)
// ---------------------------------------------------------------------------

} // extern "C"
} // namespace detail_particles_int_sweep1

