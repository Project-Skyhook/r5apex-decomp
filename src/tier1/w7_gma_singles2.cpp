// Source Engine Core: Memory pool, trace list, and arena initialization helpers

#include "tier0/platform.h"
#include <emmintrin.h>

struct IMemAlloc_GS2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GS2* g_pMemAlloc;
extern "C" IMemAlloc_GS2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GS2* GetMemAlloc_GS2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct LLInit2_GS2
{
    void* m_pVtable;      // +0x00
    void* m_pMemory;      // +0x08
    s64   m_nAlloc;       // +0x10
    s64   m_nGrow;        // +0x18
    s32   m_Head;         // +0x20
    s32   m_Tail;         // +0x24
    void* m_pElements;    // +0x28
    u8    m_bFlag30;      // +0x30
    u8    m_pad31;        // +0x31
    u16   m_wVal32;       // +0x32
    u32   m_pad34;        // +0x34
    u64   m_q38;          // +0x38
    u64   m_q40;          // +0x40
    u64   m_q48;          // +0x48
    s64   m_q50;          // +0x50
    s32   m_d58;          // +0x58
};

struct TraceListData_GS2
{
    void*  m_pVtable;     // +0x00
    void*  m_pMemory;     // +0x08
    s64    m_nAlloc;      // +0x10
    s64    m_nGrow;       // +0x18
    s64    m_nSize;       // +0x20
    u8     m_Inline[0x400]; // +0x28
    u64    m_q428;        // +0x428
    u64    m_q430;        // +0x430
    u64    m_q438;        // +0x438
    __m128 m_v440;        // +0x440
    __m128 m_v450;        // +0x450
};
static_assert(sizeof(TraceListData_GS2) == 0x460, "TraceListData_GS2");

struct BlobHdr_GS2
{
    BlobHdr_GS2* m_pPrev;
    s32          m_nSize;
};

struct MemPool_GS2
{
    s32          m_nBlockSize;  // +0x00
    s32          m_nBlocksPerBlob; // +0x04
    s32          m_nGrowMode;   // +0x08
    u32          m_pad0C;       // +0x0C
    u32          m_pad10;       // +0x10
    u16          m_nAlign;      // +0x14
    u16          m_nBlobCount;  // +0x16
    u64          m_pad18;       // +0x18
    void*        m_pHeadFree;   // +0x20
    BlobHdr_GS2* m_pHeadBlob;   // +0x28
};

struct ArenaSlab_GS2
{
    u8* m_pCur;   // +0x00
    u8* m_pEnd;   // +0x08
    u8  m_Data[0x800]; // +0x10
};
static_assert(sizeof(ArenaSlab_GS2) == 0x810, "ArenaSlab_GS2");

struct ArenaGrow_GS2
{
    ArenaSlab_GS2* m_pHead; // +0x00
    ArenaSlab_GS2* m_pCur;  // +0x08
    u8*            m_pBegin;// +0x10
    u8*            m_pPos;  // +0x18
    u8*            m_pEnd;  // +0x20
    u64            m_q28;   // +0x28
};

struct GlobEntry40_GS2
{
    u64 m_q00;
    void* m_pMem08;
    s64 m_nAlloc10;
    s64 m_nGrow18;
    u16 m_Prev20;
    u16 m_Next22;
    u32 m_pad24;
};
static_assert(sizeof(GlobEntry40_GS2) == 0x28, "GlobEntry40_GS2");

struct GlobList_GS2
{
    GlobEntry40_GS2* m_pMem;       // +0x00
    u64              m_pad08[2];
    u16              m_Head;       // +0x18
    u16              m_Tail;       // +0x1A
    u16              m_FirstFree;  // +0x1C
    u16              m_ElemCount;  // +0x1E
    u16              m_pad20;      // +0x20
    u16              m_MaxElem;    // +0x22
};

struct FreeNode_GS2
{
    u64           m_nSize;
    FreeNode_GS2* m_pPrev;
    FreeNode_GS2* m_pNext;
};

struct BigArenaSub_GS2
{
    FreeNode_GS2* m_pRoot;   // +0x00
    u64           m_nSize;   // +0x08
    u8*           m_pCur;    // +0x10
    u8*           m_pEnd;    // +0x18
    u64           m_q20;     // +0x20
};

struct BigArena_GS2
{
    u64             m_q00;          // +0x00
    u32             m_d08;          // +0x08
    u16             m_pad0C;        // +0x0C
    u16             m_w0E;          // +0x0E
    BigArenaSub_GS2* m_pSub;        // +0x10
    BigArenaSub_GS2* m_pSubInit;    // +0x18
    ArenaSlab_GS2*   m_pSlab;       // +0x20
    u64             m_q28;          // +0x28
    u64             m_q30;          // +0x30
    u64             m_q38;          // +0x38
    u64             m_q40;          // +0x40
    s64             m_q48;          // +0x48
    s32             m_d50;          // +0x50
    u32             m_pad54;        // +0x54
    u64             m_q58;          // +0x58
    u8              m_Inline[0x8000];// +0x60
    u64             m_q8060;        // +0x8060
    BigArenaSub_GS2 m_SubInline;    // +0x8068
    ArenaSlab_GS2   m_SlabInline;   // +0x8090
};

extern "C" {
extern void*        g_vtable_141329d60;
extern GlobList_GS2 g_GlobList_14172dd30;

// @decomp va=0x1401dfd20 symbol=GlobList_PurgeAll_1401dfd20 status=matched name=sub_1401dfd20 subsys=engine_core
void GlobList_PurgeAll_1401dfd20()
{
    if (g_GlobList_14172dd30.m_MaxElem == 0xFFFF)
        return;
    u16 cur = g_GlobList_14172dd30.m_Head;
    while (cur != 0xFFFF)
    {
        GlobEntry40_GS2* p = &g_GlobList_14172dd30.m_pMem[cur];
        u16 next = p->m_Next22;
        if (p->m_nGrow18 >= 0)
        {
            if (p->m_pMem08)
            {
                GetMemAlloc_GS2()->Free(p->m_pMem08);
                p->m_pMem08 = nullptr;
            }
            p->m_nAlloc10 = 0;
        }
        p->m_Prev20 = cur;
        p->m_Next22 = (next == 0xFFFF) ? g_GlobList_14172dd30.m_FirstFree : next;
        cur = next;
    }
    if (g_GlobList_14172dd30.m_Head != 0xFFFF)
        g_GlobList_14172dd30.m_FirstFree = g_GlobList_14172dd30.m_Head;
    g_GlobList_14172dd30.m_ElemCount = 0;
    g_GlobList_14172dd30.m_Head = 0xFFFF;
    g_GlobList_14172dd30.m_Tail = 0xFFFF;
}

} // extern "C"
