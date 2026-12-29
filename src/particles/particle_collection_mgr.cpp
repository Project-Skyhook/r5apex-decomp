// Particle collection, definition dictionary, operator registration, and manager helpers.

#include "tier0/platform.h"
#include <intrin.h>

extern "C" void* CreateGlobalMemAlloc();

// --- part_op_easy_int ---
namespace detail_part_op_easy_int
{
// exact-matched small non-FP leaf methods and helpers.


extern "C" {
struct EntDirtyMgrW12B
{
    u8 pad[0x78];
    u8* m_pSlots;
};
extern EntDirtyMgrW12B* g_pEntDirtyMgrW12B;

struct GlobalStateW12B
{
    u8 pad[0x18e2];
    u8 m_bFlag;
    u8 pad2[0x52d];
};
extern GlobalStateW12B* g_pGlobalStateW12B;

void EntityClearFlagW12B(void* pEnt, u32 nFlag);
}

static __forceinline void MarkEntityDirtyW12B(void* pEnt)
{
    s16 idx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pEnt) + 0x58);
    if (idx != -1)
    {
        u16* pFlags = reinterpret_cast<u16*>(g_pEntDirtyMgrW12B->m_pSlots + static_cast<s64>(idx) * 2 + 0x40);
        _InterlockedOr16(reinterpret_cast<volatile short*>(pFlags), 0x200);
    }
}

// @decomp va=0x140b5a100 symbol=Ent_SetFlagBit11W12B status=cleaned name=Entity::SetFlagBit11 subsys=particles
extern "C" void Ent_SetFlagBit11W12B(u8* pEnt, bool bClear)
{
    if (bClear)
    {
        u32 nOld = *reinterpret_cast<u32*>(pEnt + 0xc8);
        if (nOld & 0x800u)
        {
            u32 nNew = nOld & ~0x800u;
            if (nOld != nNew)
            {
                MarkEntityDirtyW12B(pEnt);
                *reinterpret_cast<u32*>(pEnt + 0xc8) = nNew;
            }
        }
        return;
    }
    EntityClearFlagW12B(pEnt, 0x800u);
}

// @decomp va=0x140b3d900 symbol=Ent_CheckGlobalFlagW12B status=cleaned name=Entity::CheckGlobalFlag subsys=particles
extern "C" bool Ent_CheckGlobalFlagW12B(u8* pSelf)
{
    s32 nIdx = *reinterpret_cast<s32*>(pSelf + 0x5b40);
    return g_pGlobalStateW12B[nIdx].m_bFlag != 0 && (*reinterpret_cast<u32*>(pSelf + 0x64a8) & 0x800u) != 0;
}

// @decomp va=0x140b35470 symbol=AttrHash_LookupW12B status=cleaned name=AttrHash::Lookup subsys=particles
extern "C" void* AttrHash_LookupW12B(u8* pTable, u32 nKey)
{
    u8* pBuckets = *reinterpret_cast<u8**>(pTable + 0x4208);
    u32 nIdx = (((nKey + 1u) * 0x9e3779b9u) / 62617u) & 0x3fffu;
    return pBuckets + static_cast<size_t>(nIdx) * 0x10;
}
} // namespace detail_part_op_easy_int

// --- part1_coll_core ---
namespace detail_part1_coll_core
{
// CParticleCollection unlink from parent CParticleSystemDefinition.


struct IParticleOperator
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual s64 GetPerParticleBytes() = 0;                          // +0x10
    virtual s64 GetPerBlockBytes() = 0;                             // +0x18
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void OnDestroyCollection(void* pColl, void* pCtx) = 0;  // +0x30
};

struct ParticleOpVec
{
    IParticleOperator** m_pMemory; // +0x00
    s64 m_nCap;                    // +0x08
    s64 m_nGrow;                   // +0x10
    s32 m_Size;                    // +0x18
    s32 _pad1c;                    // +0x1c
};

struct ParticleOffsetVec
{
    s64* m_pMemory;                // +0x00
    s64 m_nCap;                    // +0x08
    s64 m_nGrow;                   // +0x10
    s32 m_Size;                    // +0x18
    s32 _pad1c;                    // +0x1c
};

struct CParticleSystemDef
{
    u8 _pad00[0x60];
    struct CParticleCollectionNode* m_pFirstColl; // +0x60
    u8 _pad68[0x34];
    s32 m_nNumColls;                              // +0x9c
    u8 _padA0[0x168];
    ParticleOpVec m_OpLists[6];                   // +0x208..+0x2c8
    u8 _pad2C8[0x40];
    ParticleOffsetVec m_CtxOffsets[6];            // +0x308..+0x3c8
};

struct CParticleCollectionNode
{
    u8 _pad00[0x98];
    CParticleSystemDef* m_pDef;                   // +0x098
    u8 _padA0[0xc0];
    u8* m_pOpContextData;                         // +0x160
    u8 _pad168[0x5d0];
    CParticleCollectionNode* m_pDefNext;          // +0x738
    CParticleCollectionNode* m_pDefPrev;          // +0x740
    u8 _pad748[0x08];
}; // 0x750

static_assert(__builtin_offsetof(CParticleCollectionNode, m_pDef) == 0x98, "m_pDef");
static_assert(__builtin_offsetof(CParticleCollectionNode, m_pOpContextData) == 0x160, "m_pOpContextData");
static_assert(__builtin_offsetof(CParticleCollectionNode, m_pDefNext) == 0x738, "m_pDefNext");
static_assert(__builtin_offsetof(CParticleCollectionNode, m_pDefPrev) == 0x740, "m_pDefPrev");
static_assert(sizeof(CParticleCollectionNode) == 0x750, "size");

// Notifies all 6 operator lists of collection teardown and unlinks the collection from its parent definition.
// @decomp va=0x140b13d20 symbol=CParticleColl_UnlinkFromDef_140b13d20 status=cleaned name=CParticleCollection::UnlinkFromDef subsys=particles
extern "C" DECOMP_NOINLINE void CParticleColl_UnlinkFromDef_140b13d20(CParticleCollectionNode* pColl)
{
    CParticleSystemDef* pDef = pColl->m_pDef;
    if (!pDef)
        return;

    ParticleOpVec* lists[6] = {
        &pDef->m_OpLists[0],
        &pDef->m_OpLists[1],
        &pDef->m_OpLists[2],
        &pDef->m_OpLists[3],
        &pDef->m_OpLists[4],
        &pDef->m_OpLists[5],
    };

    for (s32 i = 0; i < 6; ++i)
    {
        ParticleOpVec* pVec = lists[i];
        s64 nCount = pVec->m_Size;
        for (s64 j = 0; j < nCount; ++j)
        {
            IParticleOperator* pOp = pVec->m_pMemory[j];
            pOp->OnDestroyCollection(pColl, pColl->m_pOpContextData + pDef->m_CtxOffsets[i].m_pMemory[j]);
        }
    }

    pColl->m_pDef->m_nNumColls--;
    CParticleSystemDef* pD = pColl->m_pDef;
    CParticleCollectionNode* pNext = pColl->m_pDefNext;
    if (pD->m_pFirstColl == pColl)
        pD->m_pFirstColl = pNext;
    else
        pColl->m_pDefPrev->m_pDefNext = pNext;
    if (pColl->m_pDefNext)
        pColl->m_pDefNext->m_pDefPrev = pColl->m_pDefPrev;
    pColl->m_pDefPrev = nullptr;
    pColl->m_pDefNext = nullptr;
}
} // namespace detail_part1_coll_core

// --- part1_dict_utils ---
namespace detail_part1_dict_utils
{
// Particle dictionary, pool cleanup, and command batch helpers.


struct DictMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static DictMemAlloc* g_pMemAlloc;
static FORCEINLINE DictMemAlloc* CreateGlobalMemAlloc()
{
    return reinterpret_cast<DictMemAlloc*>(::CreateGlobalMemAlloc());
}

static FORCEINLINE DictMemAlloc* GetDictMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct DeletableObj
{
    void* m_pVtbl;
    virtual ~DeletableObj() = 0;
};

struct IDeletableAt178
{
    void* vtbl[0x178 / 8];
};

struct DictUtlMemory
{
    void** m_pMemory;        // +0x00
    s64 m_nCap;              // +0x08
    s64 m_nGrow;             // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetDictMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nCap = 0;
        }
    }
};

struct DictUtlVector
{
    DictUtlMemory m_Memory;     // +0x00
    s32 m_Size;              // +0x18
    s32 _pad1c;              // +0x1c
};

// Calls scalar deleting destructor (vtable +0x178) on every non-null element and frees the backing array.
// @decomp va=0x140b1cdc0 symbol=UtlVec_PurgeAndDelete_140b1cdc0 status=cleaned name=CUtlVector::PurgeAndDeleteElements subsys=particles
extern "C" DECOMP_NOINLINE void UtlVec_PurgeAndDelete_140b1cdc0(DictUtlVector* pVec)
{
    for (s32 i = 0; i < pVec->m_Size; ++i)
    {
        void* pElem = pVec->m_Memory.m_pMemory[i];
        if (pElem)
        {
            typedef void(__fastcall* ScalarDelFn)(void*, s32);
            void** vtbl = *reinterpret_cast<void***>(pElem);
            reinterpret_cast<ScalarDelFn>(vtbl[0x178 / 8])(pElem, 1);
        }
    }
    pVec->m_Size = 0;
    pVec->m_Memory.Purge();
}

struct SpinRwLock
{
    volatile long m_nState;  // +0x00
    u32 m_nWriterThread;     // +0x04

    FORCEINLINE void UnlockWrite()
    {
        *reinterpret_cast<s64*>(this) = 0;
    }

    FORCEINLINE void LockForRead()
    {
        if (!(m_nState & 0x10000))
        {
            long cur = m_nState & 0xffff;
            if (_InterlockedCompareExchange(&m_nState, cur + 1, cur) == cur)
                return;
        }
        LockForReadSlow();
    }

    FORCEINLINE void UnlockRead()
    {
        _InterlockedDecrement(&m_nState);
    }

    void LockForReadSlow();
    void LockForWriteSlow();
};

extern "C" {
extern void sub_1404631f0(SpinRwLock* pLock);
extern void sub_1404630a0(SpinRwLock* pLock);
extern u32 (__stdcall *__imp_GetCurrentThreadId_141296978)(void);
extern u16* sub_140480190(void* pSymTable, u16* pOut, const char* pName);
extern void sub_140480280(void* pSymTable, u16* pOut, const char* pName);
extern void sub_140226bf0(void* pVec, s32 nIndex, s32 nCount);
extern void sub_140480600(void* pSymTable);
extern void sub_14117fcf0(void* pMem, size_t nSize);
extern void sub_140b14b20(void* pBegin, void* pEnd, void* pCtx);
}

struct CParticleSystemDict
{
    void** m_pItems;         // +0x00
    u8 _pad08[0x10];
    s32 m_nSize;             // +0x18
    u8 _pad1c[0x04];
    u8 m_SymTable[0x60];     // +0x20..+0x80
    SpinRwLock m_Lock;        // +0x80
};

// Returns true if nIdx is not 0xFFFF and falls within the dictionary's current size (under read lock).
// @decomp va=0x140b1c830 symbol=ParticleDict_IsValid_140b1c830 status=cleaned name=CParticleSystemDict::IsValidIndex subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleDict_IsValid_140b1c830(CParticleSystemDict* pDict, u16 nIdx)
{
    if (nIdx == 0xffff)
        return false;
    long cur;
    if (!((pDict->m_Lock.m_nState & 0x10000) != 0) &&
        ((cur = pDict->m_Lock.m_nState & 0xffff), _InterlockedCompareExchange(&pDict->m_Lock.m_nState, cur + 1, cur) == cur))
    {
    }
    else
    {
        sub_1404631f0(&pDict->m_Lock);
    }
    s32 nSize = pDict->m_nSize;
    _InterlockedDecrement(&pDict->m_Lock.m_nState);
    return static_cast<s32>(nIdx) < nSize;
}

// Reads and returns the dictionary item pointer at nIdx under a read lock.
// @decomp va=0x140b1c8a0 symbol=ParticleDict_Get_140b1c8a0 status=cleaned name=CParticleSystemDict::Element subsys=particles
extern "C" DECOMP_NOINLINE void* ParticleDict_Get_140b1c8a0(CParticleSystemDict* pDict, u16 nIdx)
{
    long cur;
    if (!((pDict->m_Lock.m_nState & 0x10000) != 0) &&
        ((cur = pDict->m_Lock.m_nState & 0xffff), _InterlockedCompareExchange(&pDict->m_Lock.m_nState, cur + 1, cur) == cur))
    {
    }
    else
    {
        sub_1404631f0(&pDict->m_Lock);
    }
    void* pRet = pDict->m_pItems[nIdx];
    _InterlockedDecrement(&pDict->m_Lock.m_nState);
    return pRet;
}

// Looks up a particle system name in the symbol table under a write lock and returns its handle.
// @decomp va=0x140b1c900 symbol=ParticleDict_Find_140b1c900 status=cleaned name=CParticleSystemDict::Find subsys=particles
extern "C" DECOMP_NOINLINE u16 ParticleDict_Find_140b1c900(CParticleSystemDict* pDict, const char* pName)
{
    SpinRwLock* pLock = &pDict->m_Lock;
    if (!(pLock->m_nState & 0x10000) && _InterlockedCompareExchange(&pLock->m_nState, 0x10000, 0) == 0)
    {
        pLock->m_nWriterThread = __imp_GetCurrentThreadId_141296978();
    }
    else
    {
        sub_1404630a0(pLock);
    }
    u16 nSym;
    u16 ret = *sub_140480190(pDict->m_SymTable, &nSym, pName);
    long* pRaw = reinterpret_cast<long*>(const_cast<long*>(&pLock->m_nState));
    pRaw[0] = 0;
    pRaw[1] = 0;
    return ret;
}

// Finds or inserts a particle system name in the symbol table and grows the item vector if needed.
// @decomp va=0x140b1c970 symbol=ParticleDict_FindOrAdd_140b1c970 status=cleaned name=CParticleSystemDict::FindOrAdd subsys=particles
extern "C" DECOMP_NOINLINE u16 ParticleDict_FindOrAdd_140b1c970(CParticleSystemDict* pDict, const char* pName)
{
    u16 nSym;
    sub_140480280(pDict->m_SymTable, &nSym, pName);
    u16 ret = nSym;
    s32 nSize = pDict->m_nSize;
    if (nSize <= static_cast<s32>(ret))
    {
        s32 nNew = static_cast<s32>(ret) + 1;
        if (nSize < nNew)
            sub_140226bf0(pDict, nSize, nNew - nSize);
    }
    return ret;
}

struct ParticlePoolEntry
{
    void* m_pData;   // +0x00
    u8 _pad08;
    u8 m_bBorrowed;  // +0x09
    u8 _pad0a[6];
}; // 0x10

struct ParticlePoolListNode
{
    ParticlePoolListNode* m_pNext; // +0x00
    void* m_pPrev;            // +0x08
    void* m_ppHead;           // +0x10
};

struct ParticlePoolItem
{
    ParticlePoolListNode* m_pList; // +0x00
    ParticlePoolEntry* m_pEntries; // +0x08
    s64 m_nCap;               // +0x10
    s64 m_nGrow;              // +0x18
    s32 m_nCount;             // +0x20
    s32 _pad24;
}; // 0x28

struct ParticlePoolVector
{
    ParticlePoolItem** m_pItems;   // +0x00
    s64 m_nCap;               // +0x08
    s64 m_nGrow;              // +0x10
    s32 m_nSize;              // +0x18
    s32 _pad1c;
};

// Frees non-borrowed pool entries, clears intrusive lists, deletes each pool item, and frees the vector.
// @decomp va=0x140b1cbf0 symbol=ParticlePoolVec_Purge_140b1cbf0 status=cleaned name=CParticlePoolVector::Purge subsys=particles
extern "C" DECOMP_NOINLINE void ParticlePoolVec_Purge_140b1cbf0(ParticlePoolVector* pVec)
{
    for (s32 i = 0; i < pVec->m_nSize; ++i)
    {
        ParticlePoolItem* pItem = pVec->m_pItems[i];
        if (pItem)
        {
            for (s32 j = 0; j < pItem->m_nCount; ++j)
            {
                void* pData = pItem->m_pEntries[j].m_pData;
                if (pData && !pItem->m_pEntries[j].m_bBorrowed)
                    GetDictMemAlloc()->Free(pData);
            }
            pItem->m_nCount = 0;
            if (pItem->m_nGrow >= 0)
            {
                if (pItem->m_pEntries)
                {
                    GetDictMemAlloc()->Free(pItem->m_pEntries);
                    pItem->m_pEntries = nullptr;
                }
                pItem->m_nCap = 0;
            }
            if (pItem->m_nGrow >= 0)
            {
                if (pItem->m_pEntries)
                {
                    GetDictMemAlloc()->Free(pItem->m_pEntries);
                    pItem->m_pEntries = nullptr;
                }
                pItem->m_nCap = 0;
            }
            ParticlePoolListNode* pCur = pItem->m_pList;
            while (pCur)
            {
                ParticlePoolListNode* pNext = pCur->m_pNext;
                pCur->m_pNext = nullptr;
                pCur->m_pPrev = nullptr;
                pCur->m_ppHead = nullptr;
                pCur = pNext;
            }
            pItem->m_pList = nullptr;
            sub_14117fcf0(pItem, 0x28);
        }
    }
    pVec->m_nSize = 0;
    if (pVec->m_nGrow >= 0)
    {
        if (pVec->m_pItems)
        {
            GetDictMemAlloc()->Free(pVec->m_pItems);
            pVec->m_pItems = nullptr;
        }
        pVec->m_nCap = 0;
    }
}
} // namespace detail_part1_dict_utils

// --- part1_op_register ---
namespace detail_part1_op_register
{
// Particle operator definition registration helper and tables.


struct ParticleOpMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static ParticleOpMemAlloc* g_pMemAlloc;
static FORCEINLINE ParticleOpMemAlloc* CreateGlobalMemAlloc()
{
    return reinterpret_cast<ParticleOpMemAlloc*>(::CreateGlobalMemAlloc());
}

static FORCEINLINE ParticleOpMemAlloc* GetParticleOpMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct ParticleOpUtlMemory
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetParticleOpMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetParticleOpMemAlloc()->Alloc(nBytes);
        }
    }
};

struct ParticleOpUtlVector
{
    ParticleOpUtlMemory<8> m_Memory; // +0x00
    s32 m_Size;                       // +0x18
    s32 _pad1c;                       // +0x1c

    FORCEINLINE void AddToTail(void* val)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        ((void**)m_Memory.m_pMemory)[elem] = val;
    }
};

struct CParticleOpMgr
{
    ParticleOpUtlVector m_OpLists[8];
};

extern "C" CParticleOpMgr* g_pParticleOpMgr_14d4e6d68;

// Appends an operator definition pointer to the manager's list for the specified operator type.
// @decomp va=0x140b1a9f0 symbol=RegisterParticleOpByType_140b1a9f0 status=cleaned name=CParticleSystemMgr::RegisterOperatorByType subsys=particles
extern "C" DECOMP_NOINLINE void RegisterParticleOpByType_140b1a9f0(void* pUnused, s32 nType, void* pOpDef)
{
    (void)pUnused;
    ParticleOpUtlVector* __restrict vec = &g_pParticleOpMgr_14d4e6d68->m_OpLists[nType];
    vec->AddToTail(pOpDef);
}
} // namespace detail_part1_op_register

// --- part1_mgr_batch1 ---
namespace detail_part1_mgr_batch1
{
// Particle system manager lookup and collection completion helpers.


extern "C" bool sub_140b1c830(void* pDict, u16 nIdx);
extern "C" void* sub_140b1c8a0(void* pDict, u16 nIdx);

struct ParticleDictHeader
{
    void** m_pItems;         // +0x00
    u8 _pad08[0x3a];
    u16 m_nDictCount;        // +0x42
};

struct ParticlePrecacheList
{
    s32* m_pItems;           // +0x00
    u8 _pad08[0x10];
    s32 m_nSize;             // +0x18
    s32 _pad1c;
};

struct CParticleSystemMgr
{
    u8 _pad00[0x100];
    ParticleDictHeader* m_pDict;      // +0x100
    u8 _pad108[0x150];
    ParticlePrecacheList m_Precache[2]; // +0x258, +0x278
};

extern "C" CParticleSystemMgr* g_pParticleSystemMgr_14d4e6d68;

// Looks up a precached particle system definition by signed index (negative indexes select list 1 via bitwise NOT).
// @decomp va=0x140b1afc0 symbol=CParticleSystemMgr_GetPrecachedDef_140b1afc0 status=cleaned name=CParticleSystemMgr::GetPrecachedDef subsys=particles
extern "C" DECOMP_NOINLINE void* CParticleSystemMgr_GetPrecachedDef_140b1afc0(void* pUnused, s32 nIndex)
{
    (void)pUnused;
    CParticleSystemMgr* pMgr = g_pParticleSystemMgr_14d4e6d68;
    ParticlePrecacheList* pList = (nIndex < 0) ? &pMgr->m_Precache[1] : &pMgr->m_Precache[0];
    s32 nIdx = (nIndex < 0) ? ~nIndex : nIndex;
    if (nIdx >= pList->m_nSize)
        return nullptr;
    ParticleDictHeader* pDict = pMgr->m_pDict;
    s32 hIdx = pList->m_pItems[nIdx];
    if (!sub_140b1c830(pDict, static_cast<u16>(hIdx)))
        return nullptr;
    return sub_140b1c8a0(pDict, static_cast<u16>(hIdx));
}

struct CParticleCollectionState
{
    u8 _pad00[0x50];
    f32 m_flCurTime;                       // +0x50
    u8 _pad54[0x28];
    f32 m_flMaxTime;                       // +0x7c
    u8 _pad80[0x2d];
    u8 m_nFlags;                           // +0xad
    u8 _padAE[0x03];
    u8 m_bFinished;                        // +0xb1
    u8 _padB2[0xb6];
    CParticleCollectionState* m_pNextSibling; // +0x168
    u8 _pad170[0x30];
    CParticleCollectionState* m_pFirstChild;  // +0x1a0
};

// Recursively checks whether a particle collection and all its children have finished past their max lifetime, caching flag bit 2.
// @decomp va=0x140b1c7a0 symbol=CParticleCollection_CheckFinished_140b1c7a0 status=cleaned name=CParticleCollection::CheckFinished subsys=particles
extern "C" DECOMP_NOINLINE bool CParticleCollection_CheckFinished_140b1c7a0(CParticleCollectionState* pColl)
{
    if (pColl->m_bFinished && pColl->m_flCurTime >= pColl->m_flMaxTime)
    {
        if (pColl->m_nFlags & 2)
            return true;
        for (CParticleCollectionState* pChild = pColl->m_pFirstChild; pChild; pChild = pChild->m_pNextSibling)
        {
            if (!CParticleCollection_CheckFinished_140b1c7a0(pChild))
                return false;
        }
        pColl->m_nFlags |= 2;
        return true;
    }
    return false;
}
} // namespace detail_part1_mgr_batch1

