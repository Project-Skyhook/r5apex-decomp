#include "tier0/platform.h"

namespace vgui
{
struct LLNode40
{
    u8  data[0x20];
    u16 prev;
    u16 next;
    u8  pad[0x04];
};
static_assert(sizeof(LLNode40) == 0x28, "LLNode40");

struct PanelList
{
    LLNode40* m_pMemory;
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

// @decomp va=0x14052ef90 symbol=?Unlink@PanelList@vgui@@QEAAXG@Z status=cleaned name=vgui::PanelList::Unlink subsys=vgui_and_input
DECOMP_NOINLINE void PanelList::Unlink(u16 elem)
{
    if (!IsValidIndex(elem))
        return;
    LLNode40* n = &m_pMemory[elem];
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
