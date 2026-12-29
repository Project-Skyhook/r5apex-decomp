// Source Engine Core: Global linked-list buffer purge helper

#include "tier0/platform.h"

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
