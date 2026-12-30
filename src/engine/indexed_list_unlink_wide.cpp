#include "tier0/pointer_bits.h"

namespace
{
struct ListNode
{
    u64 m_pad00[3];
    u32 m_prev; // 0x18
    u32 m_next; // 0x1c
};
static_assert(sizeof(ListNode) == 0x20, "ListNode size");

struct IndexedList
{
    ListNode* m_base;
    u32 m_allocCount; // 0x08
    u32 m_pad0c[3];
    u32 m_head;       // 0x18
    u32 m_tail;       // 0x1c
    u32 m_pad20;
    s32 m_count;      // 0x24
    u32 m_pad28;
    u32 m_maxIdx;     // 0x2c
};
}

// @decomp va=0x14026b6b0 size=115 status=cleaned symbol=UnlinkNode_14026B6B0 subsys=engine_core
extern "C" DECOMP_NOINLINE void UnlinkNode_14026B6B0(IndexedList* self, u32 idx)
{
    if (idx >= self->m_allocCount || idx > self->m_maxIdx)
        return;
    ListNode* node = &self->m_base[idx];
    if (node->m_prev == idx)
        return;
    if (node->m_prev != 0xffffffffu)
        PointerOps::ThroughCarry(self->m_base)[node->m_prev].m_next = node->m_next;
    else
        self->m_head = node->m_next;
    if (node->m_next != 0xffffffffu)
        self->m_base[node->m_next].m_prev = node->m_prev;
    else
        self->m_tail = node->m_prev;
    node->m_next = idx;
    node->m_prev = idx;
    --self->m_count;
}
