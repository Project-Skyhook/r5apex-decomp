#pragma once
#include "tier0/platform.h"

// Linked lists with 16-bit indices and links after the element payload.
template<class Node>
struct CUtlIndexedList
{
    Node*     m_pMemory;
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
    FORCEINLINE void UnlinkIndex(u16 elem)
    {
        if (!IsValidIndex(elem))
            return;
        Node* n = &m_pMemory[elem];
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
};
