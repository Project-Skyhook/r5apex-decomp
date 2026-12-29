// @decomp-ltcg
// Engine core intrusive linked-list unlink helper (LTCG).
#include "tier0/platform.h"

struct EngListNode60
{
    u8             pad00[0x60];
    EngListNode60* next; // +0x60
    EngListNode60* prev; // +0x68
};

struct EngList60
{
    u8             pad00[0x18];
    EngListNode60* head; // +0x18
    EngListNode60* tail; // +0x20
    u8             pad28[0x08];
    s64            count; // +0x30
    u8             pad38[0x08];
    u8             lock[16]; // +0x40
};

static DECOMP_NOINLINE bool IsAfter_1402a1720(void* list, void* node, void* lock)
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

extern "C" {

// @decomp va=0x1402a1230 size=111 status=cleaned symbol=Phys_UnlinkNode60_1402A1230
DECOMP_NOINLINE void Phys_UnlinkNode60_1402A1230(EngList60* list, EngListNode60* node)
{
    if (!node || IsAfter_1402a1720(list, node, list->lock))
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

} // extern "C"
