// VGui UtlLinkedList<Elem78, u8>::Unlink.
#include "tier0/platform.h"

namespace VguiLLW5J
{
struct LLNode78 { u8 data[0x70]; u8 prev; u8 next; u8 pad[6]; };
static_assert(sizeof(LLNode78) == 0x78, "LLNode78");

struct UtlLL78
{
    LLNode78* m_pMemory;
    u8        m_nAlloc;
    u8        pad09[0x0f];
    u8        m_Head;
    u8        m_Tail;
    u8        m_FirstFree;
    u8        m_NumElems;
    u8        pad1c;
    u8        m_LastAlloc;

    FORCEINLINE bool IsInMemory(u8 elem) const { return m_pMemory[elem].prev != elem; }
    FORCEINLINE bool IsValidIndex(u8 elem) const { return elem < m_nAlloc && elem <= m_LastAlloc && IsInMemory(elem); }
};

// @decomp va=0x1404b6d30 size=123 symbol=UtlLL78_Unlink_1404B6D30 status=cleaned name=sub_1404b6d30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL78_Unlink_1404B6D30(UtlLL78* self, u8 elem)
{
    if (self->IsValidIndex(elem))
    {
        LLNode78* n = &self->m_pMemory[elem];
        if (n->prev != 0xFF)
            self->m_pMemory[n->prev].next = n->next;
        else
            self->m_Head = n->next;
        if (n->next != 0xFF)
            self->m_pMemory[n->next].prev = n->prev;
        else
            self->m_Tail = n->prev;
        n->next = elem;
        n->prev = elem;
        --self->m_NumElems;
    }
}
} // namespace VguiLLW5J
