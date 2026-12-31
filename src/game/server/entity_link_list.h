#pragma once

#include "tier0/platform.h"

namespace ServerEntityLinks
{
struct LinkNode24
{
    u64 m_data;                 // +0x00
    s64 m_prev;                 // +0x08
    s64 m_next;                 // +0x10
};
static_assert(sizeof(LinkNode24) == 0x18, "LinkNode24 stride");

struct LinkListMgr
{
    LinkNode24* m_pMemory;      // +0x00
    s64 m_nAlloc;               // +0x08
    s64 m_pad10;                // +0x10
    s64 m_nHead;                // +0x18
    s64 m_nTail;                // +0x20
    s64 m_pad28;                // +0x28
    s64 m_nCount;               // +0x30
    s64 m_pad38;                // +0x38
    s64 m_nHighWater;           // +0x40
};

extern "C" LinkListMgr g_LinkMgr_1423A2A50;

static FORCEINLINE void UnlinkNode(s64 index)
{
    auto& list = g_LinkMgr_1423A2A50;
    if (static_cast<u64>(index) >= static_cast<u64>(list.m_nAlloc) || index > list.m_nHighWater)
        return;
    if (list.m_pMemory[index].m_prev != index)
    {
        LinkNode24* node = &list.m_pMemory[index];
        if (node->m_prev != -1)
            list.m_pMemory[node->m_prev].m_next = node->m_next;
        else
            list.m_nHead = node->m_next;
        if (node->m_next != -1)
            list.m_pMemory[node->m_next].m_prev = node->m_prev;
        else
            list.m_nTail = node->m_prev;
        node->m_next = index;
        node->m_prev = index;
        --list.m_nCount;
    }
}
}
