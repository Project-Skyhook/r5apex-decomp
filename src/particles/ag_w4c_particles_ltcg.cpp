// @decomp-ltcg
// Source Engine intrusive list unlink helper (LTCG).

#include "tier0/platform.h"

struct PhysListNode30
{
    u8              pad00[0x30];
    PhysListNode30* next; // +0x30
    PhysListNode30* prev; // +0x38
};

struct PhysList30
{
    u8              pad00[0x18];
    PhysListNode30* head; // +0x18
    PhysListNode30* tail; // +0x20
    u8              pad28[0x08];
    s64             count; // +0x30
    u8              pad38[0x08];
    u8              lock[16]; // +0x40
};

static DECOMP_NOINLINE bool sub_1403de1a0(void* list, void* node, void* lock)
{
    (void)list;
    u8* base = *static_cast<u8**>(lock);
    if (!base)
        return false;
    s64 idx = *reinterpret_cast<s64*>(static_cast<u8*>(lock) + 8);
    if (idx < 0)
        return false;
    s64 cap = *reinterpret_cast<s64*>(base + 8);
    if (idx >= cap)
        return false;
    u8* start = base + 0x10;
    if (static_cast<u8*>(node) >= start && static_cast<u8*>(node) < start + cap * 24)
        return static_cast<u8*>(node) == start + idx * 24;
    return false;
}

// @decomp va=0x140f40030 symbol=Phys_UnlinkNode30 status=cleaned name=sub_140f40030 subsys=particles
extern "C" DECOMP_NOINLINE void Phys_UnlinkNode30(PhysList30* list, PhysListNode30* node)
{
    if (!node || sub_1403de1a0(list, node, list->lock))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        list->head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        list->tail = node->next;
    node->prev = node;
    node->next = node;
    --list->count;
}
