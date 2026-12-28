// Wave 8 clean low-call pure-integer particle, entity-list, and collision helpers (batch 1).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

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
