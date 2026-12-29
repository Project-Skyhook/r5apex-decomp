// Particle dictionary, pool cleanup, and command batch helpers.

#include "tier0/platform.h"
#include <intrin.h>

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
extern "C" DictMemAlloc* CreateGlobalMemAlloc();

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
