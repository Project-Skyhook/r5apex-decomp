// Source Engine/Network: Pool cleanup, spinlock buffer handoff, and aligned allocation helpers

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
