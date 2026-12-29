// Source Tier1/Engine/Network: Composite vector purges, pool cleanup, spinlock handoff, and aligned allocators.

#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }
};
static_assert(sizeof(CUtlVector<u64, 4>) == 0x20, "CUtlVector");

struct SevenVecRecord
{
    u64                 m_q00;
    u64                 m_q08;
    CUtlVector<u64, 4>  m_Vecs[7]; // +0x10..+0xEF
};
static_assert(sizeof(SevenVecRecord) == 0xF0, "SevenVecRecord");

struct TailThreeVecOwner
{
    u8                 m_pad00[0x10];
    u8                 m_Sub10[0x4070];
    CUtlVector<u64, 4> m_Vecs[3]; // +0x4080, +0x40A0, +0x40C0
};

struct ThreeVecGroup
{
    CUtlVector<u64, 4> m_Vecs[3]; // +0x00, +0x20, +0x40
};

struct TailSubObj;
extern "C" void TailSubObj_Dtor(TailSubObj* p);

extern "C" {

// Purges all 7 vectors of a SevenVecRecord in reverse order.
// @decomp va=0x1401ea550 symbol=SevenVecRecord_Purge status=cleaned name=SevenVecRecord::Purge subsys=engine_core
void SevenVecRecord_Purge(SevenVecRecord* self)
{
    self->m_Vecs[6].ClearAndPurge();
    self->m_Vecs[5].ClearAndPurge();
    self->m_Vecs[4].ClearAndPurge();
    self->m_Vecs[3].ClearAndPurge();
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// Purges the 3 trailing vectors in reverse order and destroys the embedded sub-object.
// @decomp va=0x140223440 symbol=TailThreeVecOwner_Dtor status=cleaned name=TailThreeVecOwner::~TailThreeVecOwner subsys=engine_core
void TailThreeVecOwner_Dtor(TailThreeVecOwner* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
    TailSubObj_Dtor(reinterpret_cast<TailSubObj*>(self->m_Sub10));
}

// Purges all 3 vectors of a ThreeVecGroup in reverse order.
// @decomp va=0x1402a9260 symbol=ThreeVecGroup_Purge status=cleaned name=ThreeVecGroup::Purge subsys=engine_core
void ThreeVecGroup_Purge(ThreeVecGroup* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// Appends a zero-initialized SevenVecRecord to the vector and returns its index.
// @decomp va=0x1401e95a0 symbol=SevenVecRecord_AddToTail status=cleaned name=CUtlVector<SevenVecRecord>::AddToTail subsys=engine_core
s32 SevenVecRecord_AddToTail(CUtlVector<SevenVecRecord, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    SevenVecRecord& e = self->m_Memory.m_pMemory[elem];
    for (s32 i = 0; i < 7; ++i)
    {
        e.m_Vecs[i].m_Memory.m_pMemory = nullptr;
        e.m_Vecs[i].m_Memory.m_nAllocationCount = 0;
        e.m_Vecs[i].m_Memory.m_nGrowSize = 0;
        e.m_Vecs[i].m_Size = 0;
    }
    e.m_q00 = 0;
    return elem;
}

} // extern "C"

struct CUtlMemoryRaw
{
    void* m_pMemory; // +0x00
    s64   m_nAlloc;  // +0x08
    s64   m_nGrow;   // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrow >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAlloc = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};
static_assert(sizeof(CUtlVectorRaw) == 0x20, "CUtlVectorRaw");

struct OuterVectorRaw
{
    CUtlVectorRaw* m_pElems; // +0x00
    s64            m_nAlloc; // +0x08
    s64            m_nGrow;  // +0x10
    s32            m_Size;   // +0x18
};

struct NetDualBufObj
{
    u8            m_pad00[0x488];
    CUtlMemoryRaw m_Buf488;
    u8            m_pad4A0[0x18E8 - 0x4A0];
    CUtlMemoryRaw m_Buf18E8;
};

struct VecOwnerLink
{
    u8  m_pad00[0x4C0];
    u64 m_nOwnerPtr;
};

struct TailSubObj
{
    void*         m_pVtable;  // +0x00
    u8            m_pad08[0x40];
    VecOwnerLink* m_pOwner;   // +0x48
    u64           m_pad50;    // +0x50
    CUtlVectorRaw m_VecData;  // +0x58
};

extern "C" {
extern void* g_vtable_TailSubObj;

// Purges both backing buffers of a NetDualBufObj in reverse offset order.
// @decomp va=0x14032c7b0 symbol=NetDualBufObj_Purge status=cleaned name=NetDualBufObj::Purge subsys=network
void NetDualBufObj_Purge(NetDualBufObj* self)
{
    self->m_Buf18E8.Purge();
    self->m_Buf488.Purge();
}

// Restores the TailSubObj vtable, clears its back-pointer in the owner, and purges its vector.
// @decomp va=0x140214780 symbol=TailSubObj_Dtor status=cleaned name=TailSubObj::~TailSubObj subsys=engine_core
void DECOMP_NOINLINE TailSubObj_Dtor(TailSubObj* self)
{
    self->m_pVtable = &g_vtable_TailSubObj;
    if (self->m_pOwner)
        self->m_pOwner->m_nOwnerPtr = 0;
    self->m_VecData.ClearAndPurge();
}

// Clears the element count and purges the backing buffer of a CUtlVectorRaw.
// @decomp va=0x1401e93d0 symbol=CUtlVectorRaw_ClearAndPurge status=cleaned name=CUtlVectorRaw::ClearAndPurge subsys=engine_core
void CUtlVectorRaw_ClearAndPurge(CUtlVectorRaw* self)
{
    self->ClearAndPurge();
}

// Clears and purges every inner vector element in reverse order, then zeroes m_Size.
// @decomp va=0x1401d1990 symbol=OuterVectorRaw_ClearElements status=cleaned name=OuterVectorRaw::ClearElements subsys=engine_core
void OuterVectorRaw_ClearElements(OuterVectorRaw* self)
{
    for (s32 i = self->m_Size - 1; i >= 0; --i)
        self->m_pElems[i].ClearAndPurge();
    self->m_Size = 0;
}

} // extern "C"

struct NetChanStreamBuf
{
    u8    m_pad00[0x118];
    void* m_pMemory; // +0x118
    s64   m_nAlloc;  // +0x120
    u8    m_pad128[0x18];
    s32   m_Size;    // +0x140
};

struct PoolBlobNode
{
    PoolBlobNode* m_pNext;
};

struct CUtlMemoryPool
{
    u8            m_pad00[0x0C];
    s32           m_nBlocksAllocated; // +0x0C
    u8            m_pad10[0x06];
    u16           m_nBlobCount;       // +0x16
    u8            m_pad18[0x08];
    void*         m_pFreeList;        // +0x20
    PoolBlobNode* m_pBlobHead;        // +0x28
};

struct SharedBufferSlot
{
    void*         m_pBuf;  // +0x00
    u8            m_pad08[0x08];
    s32           m_nSize; // +0x10
    volatile long m_nLock; // +0x14
};

struct BufferHandoffCtx
{
    u8                m_pad00[0x08];
    SharedBufferSlot* m_pDst; // +0x08
    void*             m_pSrc; // +0x10
    void*             m_pBuf; // +0x18
};

extern "C" {

// Releases the backing allocation of a NetChanStreamBuf and resets alloc/size to 0.
// @decomp va=0x14025f840 symbol=CNetChan_PurgeStreams status=cleaned name=CNetChan::PurgeStreams subsys=engine_core
void CNetChan_PurgeStreams(NetChanStreamBuf* self)
{
    void* p = self->m_pMemory;
    self->m_nAlloc = 0;
    self->m_Size = 0;
    if (p)
    {
        GetMemAlloc()->Free(p);
        self->m_pMemory = nullptr;
    }
}

// Walks the linked list of pool blobs, frees each slab, and resets pool counters/heads.
// @decomp va=0x140479530 symbol=CUtlMemoryPool_FreeBlobs status=cleaned name=CUtlMemoryPool::FreeBlobs subsys=engine_core
void CUtlMemoryPool_FreeBlobs(CUtlMemoryPool* self)
{
    PoolBlobNode* p = self->m_pBlobHead;
    if (p)
    {
        do
        {
            PoolBlobNode* pNext = p->m_pNext;
            GetMemAlloc()->Free(p);
            p = pNext;
        } while (p);
    }
    self->m_nBlobCount = 0;
    self->m_nBlocksAllocated = 0;
    self->m_pFreeList = nullptr;
    self->m_pBlobHead = nullptr;
}

// Under a spinlock on m_pDst, transfers ownership of m_pBuf if the slot is empty,
// otherwise frees m_pBuf.
// @decomp va=0x140340ff0 symbol=SharedBuffer_Handoff status=cleaned name=SharedBuffer::Handoff subsys=network
void SharedBuffer_Handoff(BufferHandoffCtx* self)
{
    SharedBufferSlot* pDst = self->m_pDst;
    while (_InterlockedCompareExchange(&pDst->m_nLock, 1, 0) != 0)
        ;
    if (self->m_pDst->m_pBuf)
    {
        GetMemAlloc()->Free(self->m_pBuf);
    }
    else
    {
        self->m_pDst->m_pBuf = self->m_pBuf;
        self->m_pDst->m_nSize = 0;
    }
    _InterlockedExchange(&self->m_pDst->m_nLock, 0);
}

// Allocates nSize bytes aligned to power-of-two nAlign (minimum 8), storing the raw
// allocation pointer immediately before the returned aligned address.
// @decomp va=0x1401cb0b0 symbol=MemAlloc_AllocAligned status=cleaned name=MemAlloc_AllocAligned subsys=engine_core
void* MemAlloc_AllocAligned(size_t nSize, size_t nAlign)
{
    if ((nAlign & (nAlign - 1)) != 0)
        return nullptr;
    size_t nEffAlign = (nAlign > 8) ? nAlign : 8;
    size_t nMask = nEffAlign - 1;
    void* pRaw = GetMemAlloc()->Alloc(nSize + 8 + nMask);
    if (!pRaw)
        return nullptr;
    uintptr_t aligned = ((uintptr_t)pRaw + 8 + nMask) & ~nMask;
    ((void**)aligned)[-1] = pRaw;
    return (void*)aligned;
}

} // extern "C"

struct LinkedBufNode
{
    u64   m_q00;
    void* m_pMemory; // +0x08
    s64   m_nAlloc;  // +0x10
    s64   m_nGrow;   // +0x18
    u16   m_Prev;    // +0x20
    u16   m_Next;    // +0x22
    u32   m_pad24;   // +0x24
};
static_assert(sizeof(LinkedBufNode) == 0x28, "LinkedBufNode");

struct GlobalLinkedBufList
{
    LinkedBufNode* m_pMem;      // +0x00
    u64            m_pad08[2];
    u16            m_Head;      // +0x18
    u16            m_Tail;      // +0x1A
    u16            m_FirstFree; // +0x1C
    u16            m_ElemCount; // +0x1E
    u16            m_pad20;     // +0x20
    u16            m_MaxElem;   // +0x22
};

extern "C" {
extern GlobalLinkedBufList g_GlobalLinkedBufList;

// Frees the backing buffer of every active node in the global intrusive linked list,
// returns all nodes to the free list, and resets head/tail/count.
// @decomp va=0x1401dfd20 symbol=GlobalLinkedBufList_PurgeAll status=cleaned name=GlobalLinkedBufList::PurgeAll subsys=engine_core
void GlobalLinkedBufList_PurgeAll()
{
    if (g_GlobalLinkedBufList.m_MaxElem == 0xFFFF)
        return;
    u16 cur = g_GlobalLinkedBufList.m_Head;
    while (cur != 0xFFFF)
    {
        LinkedBufNode* p = &g_GlobalLinkedBufList.m_pMem[cur];
        u16 next = p->m_Next;
        if (p->m_nGrow >= 0)
        {
            if (p->m_pMemory)
            {
                GetMemAlloc()->Free(p->m_pMemory);
                p->m_pMemory = nullptr;
            }
            p->m_nAlloc = 0;
        }
        p->m_Prev = cur;
        p->m_Next = (next == 0xFFFF) ? g_GlobalLinkedBufList.m_FirstFree : next;
        cur = next;
    }
    if (g_GlobalLinkedBufList.m_Head != 0xFFFF)
        g_GlobalLinkedBufList.m_FirstFree = g_GlobalLinkedBufList.m_Head;
    g_GlobalLinkedBufList.m_ElemCount = 0;
    g_GlobalLinkedBufList.m_Head = 0xFFFF;
    g_GlobalLinkedBufList.m_Tail = 0xFFFF;
}

} // extern "C"
