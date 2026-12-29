// Client entity CUtlLinkedList RemoveAll helpers and container purges.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc_rm
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct Node_10_08_rm { u8 pad[0x08]; u16 m_Prev; u16 m_Next; u32 pad0C; };
struct Node_0A_06_rm { u8 pad[0x06]; u16 m_Prev; u16 m_Next; };
struct Node_10_0C_rm { u8 pad[0x0C]; u16 m_Prev; u16 m_Next; };
struct Node_140_130_rm { u8 pad[0x130]; u16 m_Prev; u16 m_Next; u8 pad134[0x0C]; };
struct Node_18_10_rm { u8 pad[0x10]; u16 m_Prev; u16 m_Next; u32 pad14; };
struct Node_64_60_rm { u8 pad[0x60]; u16 m_Prev; u16 m_Next; };

template <typename Node>
struct UtlList_rm
{
    Node* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;
    u16   m_Head;
    u16   m_Tail;
    u16   m_FirstFree;
    u16   m_Count;
    u16   m_w20;
    u16   m_w22;

    void RemoveAll()
    {
        if (m_w22 != 0xFFFFu)
        {
            u16 i = m_Head;
            while (i != 0xFFFFu)
            {
                u16 next = m_pMemory[i].m_Next;
                Node& elem = m_pMemory[i];
                elem.m_Prev = i;
                elem.m_Next = (next == 0xFFFFu) ? m_FirstFree : next;
                i = next;
            }
            if (m_Head != 0xFFFFu)
                m_FirstFree = m_Head;
            m_Head = 0xFFFFu;
            m_Tail = 0xFFFFu;
            m_Count = 0;
        }
    }
};

struct GlobalList_709c60_rm
{
    Node_18_10_rm* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_Count;
    u16 m_w20;
    u16 m_w22;
};

struct List_5ebf70_rm
{
    Node_64_60_rm* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_Count;
    u16 m_w20;
    u16 m_w22;
};

extern "C" {
    extern GlobalList_709c60_rm g_List709c60_rm;
    extern IMemAlloc_rm* g_pMemAlloc_rm;
    IMemAlloc_rm* CreateGlobalMemAlloc_rm();
    void sub_14117fcf0(void* p, size_t sz);
}
} // namespace

// @decomp va=0x1406b3190 size=117 status=cleaned symbol=UtlList_RemoveAll_6b3190
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b3190(UtlList_rm<Node_10_08_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x1406b7a60 size=117 status=cleaned symbol=UtlList_RemoveAll_6b7a60
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b7a60(UtlList_rm<Node_0A_06_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x14090d340 size=117 status=cleaned symbol=UtlList_RemoveAll_90d340
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_90d340(UtlList_rm<Node_10_0C_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x1406b3480 size=130 status=cleaned symbol=UtlList_RemoveAll_6b3480
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_6b3480(UtlList_rm<Node_140_130_rm>* self)
{
    self->RemoveAll();
}

// @decomp va=0x140709c60 size=136 status=cleaned symbol=UtlList_RemoveAll_709c60
extern "C" DECOMP_NOINLINE void UtlList_RemoveAll_709c60()
{
    if (g_List709c60_rm.m_w22 != 0xFFFFu)
    {
        u16 i = g_List709c60_rm.m_Head;
        if (i != 0xFFFFu)
        {
            do
            {
                u16 next = g_List709c60_rm.m_pMemory[i].m_Next;
                Node_18_10_rm& elem = g_List709c60_rm.m_pMemory[i];
                elem.m_Prev = i;
                elem.m_Next = (next == 0xFFFFu) ? g_List709c60_rm.m_FirstFree : next;
                i = next;
            } while (i != 0xFFFFu);
            g_List709c60_rm.m_FirstFree = (g_List709c60_rm.m_Head != 0xFFFFu) ? g_List709c60_rm.m_Head : g_List709c60_rm.m_FirstFree;
        }
        g_List709c60_rm.m_Head = 0xFFFFu;
        g_List709c60_rm.m_Tail = 0xFFFFu;
        g_List709c60_rm.m_Count = 0;
    }
}

// @decomp va=0x1405ebf70 size=211 status=cleaned symbol=DestroyList_5ebf70
extern "C" DECOMP_NOINLINE void* DestroyList_5ebf70(UtlList_rm<Node_64_60_rm>* self)
{
    self->RemoveAll();
    if (self->m_nGrowSize >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAlloc_rm* pAlloc = g_pMemAlloc_rm;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_rm();
                pMem = self->m_pMemory;
                g_pMemAlloc_rm = pAlloc;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAllocCount = 0;
    }
    sub_14117fcf0(self, 0x30);
    return self;
}
