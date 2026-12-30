#include "tier0/platform.h"

namespace engine
{
template <size_t Size>
struct IndexedNode
{
    u8  data[Size - 8];
    u16 prev;
    u16 next;
    u8  pad[0x04];
};
static_assert(sizeof(IndexedNode<136>) == 136, "IndexedNode136");
static_assert(sizeof(IndexedNode<168>) == 168, "IndexedNode168");

template <size_t Size>
struct IndexedList
{
    IndexedNode<Size>* m_pMemory;
    u16       m_nAlloc;
    u8        pad0a[0x0e];
    u16       m_Head;
    u16       m_Tail;
    u16       m_FirstFree;
    u16       m_NumElems;
    u16       pad20;
    u16       m_LastAlloc;

    FORCEINLINE bool IsInMemory(u16 elem) const
    {
        return m_pMemory[elem].prev != elem;
    }
    FORCEINLINE bool IsValidIndex(u16 elem) const
    {
        return elem < m_nAlloc && elem <= m_LastAlloc && IsInMemory(elem);
    }
    void Unlink(u16 elem);
};

template <size_t Size>
FORCEINLINE void IndexedList<Size>::Unlink(u16 elem)
{
    if (!IsValidIndex(elem))
        return;
    IndexedNode<Size>* n = &m_pMemory[elem];
    if (n->prev != 0xFFFF)
        m_pMemory[n->prev].next = n->next;
    else
        m_Head = n->next;
    if (n->next != 0xFFFF)
        m_pMemory[n->next].prev = n->prev;
    else
        m_Tail = n->prev;
    n->next = elem;
    n->prev = elem;
    --m_NumElems;
}
}

// @decomp va=0x14026c820 symbol=UnlinkIndexedNode136 status=cleaned name=engine::IndexedList136::Unlink subsys=engine_core
extern "C" DECOMP_NOINLINE void UnlinkIndexedNode136(engine::IndexedList<136>* list, u16 elem)
{
    list->Unlink(elem);
}

// @decomp va=0x1402ac740 symbol=UnlinkIndexedNode168 status=cleaned name=engine::IndexedList168::Unlink subsys=engine_core
extern "C" DECOMP_NOINLINE void UnlinkIndexedNode168(engine::IndexedList<168>* list, u16 elem)
{
    list->Unlink(elem);
}

// @decomp va=0x14038d830 symbol=UnlinkIndexedNode536 status=cleaned name=engine::IndexedList536::Unlink subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UnlinkIndexedNode536(engine::IndexedList<536>* list, u16 elem)
{
    list->Unlink(elem);
}
