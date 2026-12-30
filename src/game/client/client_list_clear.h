#pragma once
#include "tier0/platform.h"

namespace ClientLists
{
struct Node_10_0C_rm { u8 pad[0x0C]; u16 m_Prev; u16 m_Next; };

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
}
