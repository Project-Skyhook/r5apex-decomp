// Source Engine: Model, Data Cache, ModelLoader & StudioRenderContext subsystem

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "mathlib/vector.h"
#include <intrin.h>

// ============================================================================
// Interfaces & Data Structures
// ============================================================================

struct StudioRefCounted_t
{
    virtual void* VectorDtor(u32 flags) = 0; // +0x00
    virtual bool  OnFinalRelease() = 0;      // +0x08
    volatile long m_nRefCount;               // +0x08
};

struct ICvar
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0;
    virtual void UnregisterConCommands(int nId) = 0; // +0x58
};

struct StudioHdr_t;

struct StudioMDLData_t
{
    StudioHdr_t* m_pStudioHdr;  // +0x00
    void*        m_pMeta;       // +0x08
    u8           m_pad10[0x18]; // +0x10
    u8*          m_pExtraBase;  // +0x28
    u8           m_pad30[0x18]; // +0x30
    u32          m_nFlags;      // +0x48
};

struct MDLCacheLinkedItem_t;

struct MDLCacheEntry_t
{
    StudioMDLData_t*  m_pMDL;        // +0x00
    StudioMDLData_t*  m_pFallback;   // +0x08
    u16               m_nRefCount;   // +0x10
    u16               m_nFlags;      // +0x12
    u16               m_hMDL;        // +0x14
    u16               m_pad16;       // +0x16
    void*             m_pUserData;   // +0x18
    void*             m_pHwHolder;   // +0x20
    u64               m_HwDataPtr;   // +0x28
    u8                m_pad30[0x6C]; // +0x30
    s32               m_nAllocId;    // +0x9C
};

struct MDLCacheSlot_t
{
    u64              m_pad00;  // +0x00
    void*            m_pName;  // +0x08
    MDLCacheEntry_t* m_pEntry; // +0x10
};

struct MDLNotifyEntry_t
{
    u64   m_pad00;
    u64   m_pad08;
    void* m_pData; // +0x10
};

struct CMDLCache
{
    void**             m_vtable;        // +0x00
    u64                m_pad08;         // +0x08
    MDLCacheSlot_t*    m_pSlots;        // +0x10
    u8                 m_pad18[0x78];   // +0x18
    MDLNotifyEntry_t** m_pNotifyList2;  // +0x90
    u8                 m_pad98[0x10];   // +0x98
    int                m_nNotifyCount2; // +0xA8
    u32                m_padAC;         // +0xAC
    void             (*m_pfnNotify)(void*); // +0xB0
};

struct DataCacheStatus_t
{
    u64 m_nBytes;        // +0x00
    u64 m_nItems;        // +0x08
    u64 m_nBytesLocked;  // +0x10
    u64 m_nItemsLocked;  // +0x18
    u64 m_nFindRequests; // +0x20
    u64 m_nFindHits;     // +0x28
};

struct DataCacheLimits_t
{
    u64 m_nMaxBytes; // +0x00
    u64 m_nMaxItems; // +0x08
    u64 m_nMinBytes; // +0x10
    u64 m_nMinItems; // +0x18
};

struct IDataCacheParent
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Flush(bool bUnlockedOnly, bool bNotify) = 0; // +0x70
};

struct IDataCacheSection
{
    virtual void  Slot00() = 0; virtual void  Slot01() = 0; virtual void  Slot02() = 0; virtual void  Slot03() = 0;
    virtual void  Slot04() = 0; virtual void  Slot05() = 0; virtual void  Slot06() = 0; virtual void  Slot07() = 0;
    virtual void  Slot08() = 0; virtual void  Slot09() = 0; virtual void  Slot10() = 0; virtual void  Slot11() = 0;
    virtual void  Slot12() = 0; virtual void  Slot13() = 0; virtual void  Slot14() = 0; virtual void  Slot15() = 0;
    virtual void  Slot16() = 0; virtual void  Slot17() = 0; virtual void  Slot18() = 0; virtual void  Slot19() = 0;
    virtual void  Slot20() = 0;
    virtual void* DoFind(u64 id) = 0; // +0xA8
};

struct CDataCache
{
    void**              m_vtable;        // +0x00
    u8                  m_Storage[0x08]; // +0x08
    u64                 m_nBytesUsed;    // +0x10
    u8                  m_pad18[0x98];   // +0x18
    DataCacheStatus_t   m_Status;        // +0xB0..+0xDF
    IDataCacheSection** m_pSections;     // +0xE0
    u8                  m_padE8[0x18];   // +0xE8
    bool                m_bInFlush;      // +0x100
};

struct CDataCacheSection
{
    void**            m_vtable;   // +0x00
    void*             m_pManager; // +0x08
    DataCacheStatus_t m_Status;   // +0x10..+0x3F
    DataCacheLimits_t m_Limits;   // +0x40..+0x5F
};

struct CDataManagerBase
{
    void** m_vtable;      // +0x00
    u8     m_pad08[0x10]; // +0x08
    u8     m_Mem[0x66];   // +0x18
    u16    m_nFlags;      // +0x7E
    u8     m_Lock[0x28];  // +0x80
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern u8              g_MDLCacheLock[0x28];
extern MDLCacheSlot_t* g_pMDLCacheEntries;
extern ICvar*          g_pCVar;
extern bool            g_bCVarRegistered;
extern int             g_nCVarDLLId;

extern void* g_CDataManagerBaseVtable;
extern void* g_CDataManagerVtable1;
extern void* g_CDataManagerVtable2;

extern StudioMDLData_t* CMDLCache__FindMDL(CMDLCache* self, u16 hMDL, MDLCacheLinkedItem_t* pItem);
extern StudioHdr_t*     CMDLCache__FindUncachedMDL(CMDLCache* self, u16 hMDL, MDLCacheEntry_t* pEntry, MDLCacheLinkedItem_t* pItem);
extern void             CMDLCache__FindCachedMDL(CMDLCache* self, MDLCacheEntry_t* pEntry, MDLCacheLinkedItem_t* pItem);
extern StudioMDLData_t* CMDLCache__ResolveMDL(CMDLCache* self, StudioMDLData_t* pMDL, u16 hMDL);
extern void             CMDLCache__FlushEntry(CMDLCache* self, MDLCacheEntry_t* pEntry);
extern void             MDLCache_ReleaseAlloc(s32 id);
extern void             MDLCache_FreeAlloc(s32 id);
extern void             DataManagerBase_DestroyMemory(void* pMem);
extern u64              DataManagerBase_FreeAll(void* pMgr);
extern u64              DataManagerBase_FlushAll(void* pMgr);
extern int              DataCache_FindSectionIndex(CDataCache* self, const char* pName);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCS);
extern __declspec(dllimport) int  __stdcall TryEnterCriticalSection(void* lpCS);
}

static DECOMP_FORCEINLINE bool MatchExactStringN(const char* a, const char* b, intp count)
{
    while (count > 0)
    {
        u8 ca = (u8)*a;
        --count;
        if (ca != (u8)*b)
            return false;
        if (!ca)
            return true;
        ++a;
        ++b;
    }
    return true;
}

static DECOMP_FORCEINLINE MDLCacheEntry_t* LookupMDLEntry(u16 hMDL)
{
    EnterCriticalSection(g_MDLCacheLock);
    MDLCacheEntry_t* pEntry = g_pMDLCacheEntries[hMDL].m_pEntry;
    LeaveCriticalSection(g_MDLCacheLock);
    return pEntry;
}

// ============================================================================
// CDataManager, CDataCacheSection & CDataCache
// ============================================================================

// @decomp va=0x1401d7240 symbol=CDataManager_TryLock status=cleaned name=CDataManager::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CDataManager_TryLock(CDataManagerBase* self)
{
    return TryEnterCriticalSection(self->m_Lock) != 0;
}

// @decomp va=0x1401d7270 symbol=CDataManager_VectorDtor1 status=cleaned name=CDataManager::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataManager_VectorDtor1(CDataManagerBase* self, u32 flags)
{
    self->m_vtable = &g_CDataManagerVtable1;
    if (self->m_nFlags & 2)
    {
        DataManagerBase_FlushAll(self);
        self->m_nFlags |= 1;
    }
    DeleteCriticalSection(self->m_Lock);
    self->m_vtable = &g_CDataManagerBaseVtable;
    DataManagerBase_DestroyMemory(self->m_Mem);
    if (flags & 1)
    {
        operator_delete_sized(self, 0xA8);
    }
    return self;
}

// @decomp va=0x1401f8730 symbol=CDataManager_VectorDtor2 status=cleaned name=CDataManager::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataManager_VectorDtor2(CDataManagerBase* self, u32 flags)
{
    self->m_vtable = &g_CDataManagerVtable2;
    if (self->m_nFlags & 2)
    {
        DataManagerBase_FlushAll(self);
        self->m_nFlags |= 1;
    }
    DeleteCriticalSection(self->m_Lock);
    self->m_vtable = &g_CDataManagerBaseVtable;
    DataManagerBase_DestroyMemory(self->m_Mem);
    if (flags & 1)
    {
        operator_delete_sized(self, 0xA8);
    }
    return self;
}

// @decomp va=0x1401f6100 symbol=CDataCacheSection_GetStatus status=cleaned name=CDataCacheSection::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE void CDataCacheSection_GetStatus(CDataCacheSection* self, DataCacheStatus_t* pStatus, DataCacheLimits_t* pLimits)
{
    if (pStatus)
    {
        *pStatus = self->m_Status;
    }
    if (pLimits)
    {
        *pLimits = self->m_Limits;
    }
}

// @decomp va=0x1401f6460 symbol=CDataCacheSection_Find status=cleaned name=CDataCacheSection::vfunc_7 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CDataCacheSection_Find(CDataCacheSection* self, u64 id)
{
    ++self->m_Status.m_nFindRequests;
    void* pResult = ((IDataCacheSection*)self)->DoFind(id);
    if (pResult)
    {
        ++self->m_Status.m_nFindHits;
    }
    return pResult;
}

// @decomp va=0x1401f7270 symbol=CDataCache_Shutdown status=cleaned name=CDataCache::vfunc_5 subsys=engine_core
extern "C" DECOMP_NOINLINE void CDataCache_Shutdown(CDataCache* self)
{
    ((IDataCacheParent*)self)->Flush(false, false);
    if (g_pCVar && g_bCVarRegistered)
    {
        g_pCVar->UnregisterConCommands(g_nCVarDLLId);
        g_nCVarDLLId = -1;
        g_bCVarRegistered = false;
    }
}

// @decomp va=0x1401f7320 symbol=CDataCache_GetStatus status=cleaned name=CDataCache::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CDataCache_GetStatus(CDataCache* self, DataCacheStatus_t* pStatus, DataCacheLimits_t* pLimits)
{
    if (pStatus)
    {
        *pStatus = self->m_Status;
    }
    if (pLimits)
    {
        pLimits->m_nMaxBytes = (u64)-1;
        pLimits->m_nMinBytes = 0;
        pLimits->m_nMinItems = 0;
        pLimits->m_nMaxItems = (u64)-1;
        pLimits->m_nMaxBytes = self->m_nBytesUsed;
    }
}

// @decomp va=0x1401f7660 symbol=CDataCache_FindSection status=cleaned name=CDataCache::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE IDataCacheSection* CDataCache_FindSection(CDataCache* self, const char* pName)
{
    int idx = DataCache_FindSectionIndex(self, pName);
    if (idx != -1)
        return self->m_pSections[idx];
    return NULL;
}

// @decomp va=0x1401f76c0 symbol=CDataCache_Flush status=cleaned name=CDataCache::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 CDataCache_Flush(CDataCache* self, bool bUnlockedOnly)
{
    if (self->m_bInFlush)
        return 0;

    self->m_bInFlush = true;
    u64 result;
    if (bUnlockedOnly)
    {
        result = DataManagerBase_FreeAll(self->m_Storage);
    }
    else
    {
        result = DataManagerBase_FlushAll(self->m_Storage);
    }
    self->m_bInFlush = false;
    return result;
}

// ============================================================================
// CMDLCache methods
// ============================================================================

// @decomp va=0x1401e5860 symbol=CMDLCache_QueryInterface status=cleaned name=CMDLCache::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_QueryInterface(CMDLCache* self, const char* pInterfaceName)
{
    if (MatchExactStringN(pInterfaceName, "MDLCache004", 12))
    {
        return self;
    }
    return NULL;
}

// @decomp va=0x1401e62d0 symbol=CMDLCache_AddRef status=cleaned name=CMDLCache::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_AddRef(CMDLCache* /*self*/, u16 hMDL)
{
    EnterCriticalSection(g_MDLCacheLock);
    ++g_pMDLCacheEntries[hMDL].m_pEntry->m_nRefCount;
    LeaveCriticalSection(g_MDLCacheLock);
}

// @decomp va=0x1401e64c0 symbol=CMDLCache_ReleaseAlloc status=cleaned name=CMDLCache::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_ReleaseAlloc(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    if (pEntry)
    {
        s32 id = pEntry->m_nAllocId;
        if (id != -1)
        {
            pEntry->m_nAllocId = -1;
            MDLCache_ReleaseAlloc(id);
            MDLCache_FreeAlloc(id);
        }
    }
}

// @decomp va=0x1401e7290 symbol=CMDLCache_GetMDLFlags status=cleaned name=CMDLCache::vfunc_17 subsys=engine_core
extern "C" DECOMP_NOINLINE u32 CMDLCache_GetMDLFlags(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    return pEntry->m_pMDL->m_nFlags;
}

// @decomp va=0x1401e7080 symbol=CMDLCache_GetHwDataPtr status=cleaned name=CMDLCache::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_GetHwDataPtr(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    return &pEntry->m_HwDataPtr;
}

// @decomp va=0x1401e7cf0 symbol=CMDLCache_GetExtraData status=cleaned name=CMDLCache::vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_GetExtraData(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    StudioMDLData_t* pMDL = pEntry->m_pMDL;
    if (pMDL)
        return pMDL->m_pExtraBase;
    return pMDL->m_pStudioHdr;
}

// @decomp va=0x1401e6c70 symbol=CMDLCache_GetResolvedMDL status=cleaned name=CMDLCache::vfunc_27 subsys=engine_core
extern "C" DECOMP_NOINLINE StudioMDLData_t* CMDLCache_GetResolvedMDL(CMDLCache* self, u16 hMDL)
{
    StudioMDLData_t* pMDL = CMDLCache__FindMDL(self, hMDL, NULL);
    if (!pMDL)
        return NULL;
    return CMDLCache__ResolveMDL(self, pMDL, hMDL);
}

// @decomp va=0x1401e7e20 symbol=CMDLCache_FlushHandle status=cleaned name=CMDLCache::vfunc_32 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_FlushHandle(CMDLCache* self, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    CMDLCache__FlushEntry(self, pEntry);
}

// @decomp va=0x1401e7d40 symbol=CMDLCache_SetUserData status=cleaned name=CMDLCache::vfunc_33 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_SetUserData(CMDLCache* /*self*/, u16 hMDL, void* pUserData)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    pEntry->m_pUserData = pUserData;
}

// @decomp va=0x1401e7d90 symbol=CMDLCache_GetUserData status=cleaned name=CMDLCache::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_GetUserData(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    return pEntry->m_pUserData;
}

// @decomp va=0x1401e7dd0 symbol=CMDLCache_IsErrorModel status=cleaned name=CMDLCache::vfunc_35 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CMDLCache_IsErrorModel(CMDLCache* /*self*/, u16 hMDL)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    return (pEntry->m_nFlags >> 2) & 1;
}

// @decomp va=0x1401e5eb0 symbol=CMDLCache_GetModelName status=cleaned name=CMDLCache::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_GetModelName(CMDLCache* self, u16 hMDL)
{
    EnterCriticalSection(g_MDLCacheLock);
    void* pName = self->m_pSlots[hMDL].m_pName;
    LeaveCriticalSection(g_MDLCacheLock);
    return pName;
}

// @decomp va=0x1401e7fe0 symbol=CMDLCache_ReleaseRefCounted status=cleaned name=CMDLCache::vfunc_39 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_ReleaseRefCounted(CMDLCache* /*self*/, StudioRefCounted_t* pObj)
{
    if (_InterlockedExchangeAdd(&pObj->m_nRefCount, -1) == 1)
    {
        if (pObj->OnFinalRelease())
        {
            pObj->VectorDtor(1);
        }
    }
}

// @decomp va=0x1401e5110 symbol=CMDLCache_NotifyAll2 status=cleaned name=CMDLCache::vfunc_53 subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_NotifyAll2(CMDLCache* self)
{
    if (!self->m_pfnNotify)
        return;

    EnterCriticalSection(g_MDLCacheLock);
    void (*fn)(void*) = self->m_pfnNotify;
    for (int i = 0; i < self->m_nNotifyCount2; ++i)
    {
        fn(self->m_pNotifyList2[i]->m_pData);
    }
    self->m_nNotifyCount2 = 0;
    LeaveCriticalSection(g_MDLCacheLock);
}

// @decomp va=0x1401e7900 symbol=CMDLCache_FindMDL status=cleaned name=CMDLCache__FindMDL subsys=engine_core
extern "C" DECOMP_NOINLINE StudioHdr_t* CMDLCache_FindMDL(CMDLCache* self, u16 hMDL, MDLCacheLinkedItem_t* pItem)
{
    MDLCacheEntry_t* pEntry = LookupMDLEntry(hMDL);
    if (pEntry->m_nFlags & 0x600)
    {
        StudioMDLData_t* pMDL = pEntry->m_pMDL;
        if (pMDL)
        {
            if (pItem)
            {
                CMDLCache__FindCachedMDL(self, pEntry, pItem);
                pMDL = pEntry->m_pMDL;
            }
        }
        else
        {
            pMDL = pEntry->m_pFallback;
            if (!pMDL)
                goto uncached;
        }
        StudioHdr_t* pHdr = pMDL->m_pStudioHdr;
        if (pHdr)
            return pHdr;
    }
uncached:
    return CMDLCache__FindUncachedMDL(self, hMDL, pEntry, pItem);
}

// ============================================================================
// CModelLoader & CStudioRenderContext
// ============================================================================

struct IMDLCacheVtable_t
{
    virtual void  Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void  Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void  Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void  Slot12() = 0;
    virtual void* GetStudioHdr(u16 hMDL, void* pItem) = 0; // +0x68
};

struct IMaterialSystemReg_t
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void RegisterRenderData(void* pDesc) = 0; // +0xA8
};

struct ModelBounds_t
{
    u8  m_pad00[0x140];
    u16 m_hMDL; // +0x140
};

struct Matrix4x4_t
{
    float m[16];
};

struct CModelLoader_t
{
    u8          m_pad00[0x90];
    Matrix4x4_t m_WorldToScreen; // +0x90
};

struct LightDesc_t
{
    u8 data[0x50];
};

struct CStudioRenderContext_t
{
    void**      m_vtable;           // +0x00
    Vector      m_vViewOrigin;      // +0x08
    Vector      m_vViewRight;       // +0x14
    Vector      m_vViewUp;          // +0x20
    Vector      m_vViewPlaneNormal; // +0x2C
    float       m_flNear;           // +0x38
    float       m_flFar;            // +0x3C
    u8          m_pad40[0x10];      // +0x40
    LightDesc_t m_Lights[3];        // +0x50
    int         m_nLightTypes[2];   // +0x140
    u32         m_pad148;
    int         m_nLightCount;      // +0x14C
    u32         m_pad150;
    int         m_nEyeFlag;         // +0x154
};

extern "C" {
extern void*                 g_CStudioRenderContextVtable;
extern IMDLCacheVtable_t*    g_pMDLCache;
extern IMaterialSystemReg_t* g_pMaterialSystem;
extern void*                 g_pStudioRenderSystem;
extern void*                 g_pStudioMatSys;
extern void*                 g_pStudioOtherSys;
extern void*                 g_pStudioMatSys2;
extern u8                    g_StudioDefaultSys[64];
extern u8                    g_StudioDefaultMDLCache[64];
extern int                   g_nStudioInitCount;
extern u64                   g_StudioRenderRegDesc;

extern void  Engine_memset(void* dst, int val, size_t len);
extern void* CModelLoader_FindModel(CModelLoader_t* self, const char* name);
extern void  CModelLoader_LoadModel(CModelLoader_t* self, void* pModel);
}

// @decomp va=0x140256290 symbol=CModelLoader_GetExtraData status=cleaned name=CModelLoader::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelLoader_GetExtraData(void* /*self*/, const ModelBounds_t* pModel)
{
    return g_pMDLCache->GetStudioHdr(pModel->m_hMDL, NULL);
}

// @decomp va=0x1402537c0 symbol=CModelLoader_GetModelForName status=cleaned name=CModelLoader::vfunc_8 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelLoader_GetModelForName(CModelLoader_t* self, const char* name)
{
    void* pModel = CModelLoader_FindModel(self, name);
    CModelLoader_LoadModel(self, pModel);
    return pModel;
}

// @decomp va=0x1402562b0 symbol=CModelLoader_GetMatrix status=cleaned name=CModelLoader::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelLoader_GetMatrix(const CModelLoader_t* self, Matrix4x4_t* pOut)
{
    *pOut = self->m_WorldToScreen;
}

// @decomp va=0x140456630 symbol=CStudioRenderContext_ScalarDtor status=cleaned name=CStudioRenderContext::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CStudioRenderContext_ScalarDtor(void** self, u32 flags)
{
    *self = &g_CStudioRenderContextVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x158);
    }
    return self;
}

// @decomp va=0x140456660 symbol=CStudioRenderContext_Connect status=cleaned name=CStudioRenderContext::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CStudioRenderContext_Connect(void* /*self*/)
{
    void* pSys = g_pStudioRenderSystem;
    if (!pSys)
        pSys = g_StudioDefaultSys;
    ++g_nStudioInitCount;
    g_pStudioRenderSystem = pSys;
    g_pStudioMatSys2 = g_StudioDefaultMDLCache;
    if (!g_pStudioMatSys || !g_pStudioOtherSys)
        return false;
    g_StudioRenderRegDesc = 4;
    g_pMaterialSystem->RegisterRenderData(&g_StudioRenderRegDesc);
    return true;
}

// @decomp va=0x140457ae0 symbol=CStudioRenderContext_ClearView status=cleaned name=CStudioRenderContext::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_ClearView(CStudioRenderContext_t* self)
{
    self->m_vViewOrigin.y = 0.0f; self->m_vViewOrigin.z = 0.0f; self->m_vViewOrigin.x = 0.0f;
    self->m_vViewRight.y = 0.0f; self->m_vViewRight.z = 0.0f; self->m_vViewRight.x = 0.0f;
    self->m_vViewUp.y = 0.0f; self->m_vViewUp.z = 0.0f; self->m_vViewUp.x = 0.0f;
    self->m_vViewPlaneNormal.y = 0.0f; self->m_vViewPlaneNormal.z = 0.0f; self->m_vViewPlaneNormal.x = 0.0f;
    self->m_flNear = 0.0f; self->m_flFar = 0.0f;
    self->m_nEyeFlag = 0;
}

// @decomp va=0x1404579c0 symbol=CStudioRenderContext_PushLight status=cleaned name=CStudioRenderContext::vfunc_28 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_PushLight(CStudioRenderContext_t* self, const LightDesc_t* pLight, int nType)
{
    int idx = self->m_nLightCount;
    self->m_nLightCount = idx + 1;
    self->m_nLightTypes[idx + 1] = nType;
    LightDesc_t* pDst = &self->m_Lights[self->m_nLightCount];
    if (pLight)
    {
        *pDst = *pLight;
    }
    else
    {
        Engine_memset(pDst, 0, sizeof(LightDesc_t));
    }
}
