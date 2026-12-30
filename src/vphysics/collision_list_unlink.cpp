#include "tier0/platform.h"

namespace physics
{
struct IndexedNode10
{
    u8  data[0x6];
    u16 prev;
    u16 next;
};
static_assert(sizeof(IndexedNode10) == 0xa, "IndexedNode10");

struct IndexedList10
{
    IndexedNode10* m_pMemory;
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

// @decomp va=0x14058eca0 symbol=?Unlink@IndexedList10@physics@@QEAAXG@Z status=cleaned name=physics::IndexedList10::Unlink subsys=physics
DECOMP_NOINLINE void IndexedList10::Unlink(u16 elem)
{
    if (!IsValidIndex(elem))
        return;
    IndexedNode10* n = &m_pMemory[elem];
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
