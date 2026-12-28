// Source Engine/Network: Memory allocation, pool cleanup, and lock-protected buffer handoff helpers

#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc_GS
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GS* g_pMemAlloc;
extern "C" IMemAlloc_GS* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GS* GetMemAlloc_GS()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct GridAlloc_GS
{
    void* m_pData;  // +0x00
    s32   m_nDim;   // +0x08
};

struct UtlVecPurge_GS
{
    u8    m_pad00[0x118];
    void* m_pMemory; // +0x118
    s64   m_nAlloc;  // +0x120
    u8    m_pad128[0x18];
    s32   m_Size;    // +0x140
};

struct SListNode_GS
{
    SListNode_GS* m_pNext;
};

struct SListHead_GS
{
    SListNode_GS* m_pHead;
    SListNode_GS* m_pTail;
};

struct PoolNode_GS
{
    u8           m_pad00[0x0C];
    s32          m_nVal0C;   // +0x0C
    u8           m_pad10[0x06];
    u16          m_wCount16; // +0x16
    u8           m_pad18[0x08];
    void*        m_pFree20;  // +0x20
    SListNode_GS* m_pBlob28; // +0x28
};

struct VecTripleElem_GS
{
    void* m_p00;
    s32   m_n08;
    u32   m_pad0C;
    void* m_pMem10;
};

struct VecTriple_GS
{
    VecTripleElem_GS m_Arr[3];
};

struct TableHdr_GS
{
    u8  m_pad00[0x0C];
    u32 m_nCount0C;
    u8  m_pad10[0x04];
    s32 m_nSize14;
};

struct SocketBuf_GS
{
    void* m_pSocket;     // +0x00
    s32   m_nLen08;      // +0x08
    u8    m_pad0C[0x800];
    u8    m_bFlag80C;    // +0x80C
    u8    m_bFlag80D;    // +0x80D
};

struct NetConsoleMgr_GS
{
    u8 m_pad00[0x169];
    u8 m_bFlag169;
};

struct PtrVec_GS
{
    void** m_pMemory; // +0x00
    u8     m_pad08[0x10];
    s32    m_Size;    // +0x18
};

struct LLInitObj_GS
{
    void* m_pVtable;      // +0x00
    void* m_pMemory;      // +0x08
    s64   m_nAlloc;       // +0x10
    s64   m_nGrow;        // +0x18
    s32   m_Head;         // +0x20
    s32   m_Tail;         // +0x24
    void* m_pElements;    // +0x28
    s32   m_FirstFree;    // +0x30
};

struct SharedBufDst_GS
{
    void*        m_pBuf;     // +0x00
    u8           m_pad08[0x08];
    s32          m_nSize10;  // +0x10
    volatile long m_nLock14;  // +0x14
};

struct SharedBufSrc_GS
{
    u8     m_pad00[0x20];
    size_t m_nSize20;
};

struct HandoffObj_GS
{
    u8               m_pad00[0x08];
    SharedBufDst_GS* m_pDst;   // +0x08
    SharedBufSrc_GS* m_pSrc;   // +0x10
    void*            m_pBuf;   // +0x18
};

struct DtorMemObj_GS
{
    void* m_pVtable;      // +0x00
    u8    m_pad08[0x80];
    void* m_pMemory;      // +0x88
    s64   m_nAlloc;       // +0x90
    s64   m_nGrow;        // +0x98
    s64   m_nExtra;       // +0xA0
};

struct RingNode_GS
{
    u8           m_pad00[0x08];
    RingNode_GS* m_pPrev; // +0x08
    RingNode_GS* m_pNext; // +0x10
};

struct RingList_GS
{
    RingNode_GS* m_pHead; // +0x00
    u8           m_pad08[0x08];
    RingNode_GS* m_pTail; // +0x10
    u8           m_pad18[0x08];
    void*        m_pObj;  // +0x20
};

extern "C" {
extern void*        g_PtrArr_2da150[];
extern TableHdr_GS* g_pTable_1dfe50;
extern void*        g_vtable_14047bc90;
extern void*        g_vtable_141329e00;
extern void         Tail_1401e0190(TableHdr_GS* pTbl, s32 idx, void* pMem);
extern void         Tail_14117fcf0(void* pObj, s32 flag);

// @decomp va=0x14025f840 symbol=UtlVec_Purge_14025f840 status=matched name=sub_14025f840 subsys=engine_core
void UtlVec_Purge_14025f840(UtlVecPurge_GS* self)
{
    void* p = self->m_pMemory;
    self->m_nAlloc = 0;
    self->m_Size = 0;
    if (p)
    {
        GetMemAlloc_GS()->Free(p);
        self->m_pMemory = nullptr;
    }
}

// @decomp va=0x140479530 symbol=Pool_FreeBlobs_140479530 status=matched name=sub_140479530 subsys=engine_core
void Pool_FreeBlobs_140479530(PoolNode_GS* self)
{
    SListNode_GS* p = self->m_pBlob28;
    if (p)
    {
        do
        {
            SListNode_GS* pNext = p->m_pNext;
            GetMemAlloc_GS()->Free(p);
            p = pNext;
        } while (p);
    }
    self->m_wCount16 = 0;
    self->m_nVal0C = 0;
    self->m_pFree20 = nullptr;
    self->m_pBlob28 = nullptr;
}

// @decomp va=0x140340ff0 symbol=BufHandoff_B_140340ff0 status=matched name=sub_140340ff0 subsys=network
void BufHandoff_B_140340ff0(HandoffObj_GS* self)
{
    SharedBufDst_GS* pDst = self->m_pDst;
    while (_InterlockedCompareExchange(&pDst->m_nLock14, 1, 0) != 0)
        ;
    if (self->m_pDst->m_pBuf)
    {
        GetMemAlloc_GS()->Free(self->m_pBuf);
    }
    else
    {
        self->m_pDst->m_pBuf = self->m_pBuf;
        self->m_pDst->m_nSize10 = 0;
    }
    _InterlockedExchange(&self->m_pDst->m_nLock14, 0);
}

// @decomp va=0x1401cb0b0 symbol=MemAlloc_Aligned_1401cb0b0 status=matched name=sub_1401cb0b0 subsys=engine_core
void* MemAlloc_Aligned_1401cb0b0(size_t nSize, size_t nAlign)
{
    if ((nAlign & (nAlign - 1)) != 0)
        return nullptr;
    size_t nEffAlign = (nAlign > 8) ? nAlign : 8;
    size_t nMask = nEffAlign - 1;
    void* pRaw = GetMemAlloc_GS()->Alloc(nSize + 8 + nMask);
    if (!pRaw)
        return nullptr;
    uintptr_t aligned = ((uintptr_t)pRaw + 8 + nMask) & ~nMask;
    ((void**)aligned)[-1] = pRaw;
    return (void*)aligned;
}

} // extern "C"
