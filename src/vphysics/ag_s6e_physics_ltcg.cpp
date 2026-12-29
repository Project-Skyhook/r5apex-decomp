// @decomp-ltcg
// Source Engine: Physics intrusive list node unlink helper (LTCG).
#include "tier0/platform.h"

struct PhysListNodeB
{
    u8 pad00[0x08];
    PhysListNodeB* next; // +0x08
    PhysListNodeB* prev; // +0x10
};

struct PhysListB
{
    u8 pad00[0x18];
    PhysListNodeB* head; // +0x18
    PhysListNodeB* tail; // +0x20
    u8 pad28[0x08];
    s64 count;           // +0x30
    u8 pad38[0x08];
    u8 lock[16];         // +0x40
};

static DECOMP_NOINLINE bool Phys_CheckLockB_ltcg(void* list, void* node, void* lock)
{
    (void)list;
    u8* base = *(u8**)lock;
    if (!base)
        return false;
    s64 idx = *(s64*)((u8*)lock + 8);
    if (idx < 0)
        return false;
    s64 cap = *(s64*)(base + 8);
    if (idx >= cap)
        return false;
    u8* start = base + 0x10;
    if ((u8*)node >= start && (u8*)node < start + cap * 24)
        return (u8*)node == start + idx * 24;
    return false;
}

// @decomp va=0x14059fb30 symbol=Phys_UnlinkNodeB status=cleaned name=sub_14059fb30 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_UnlinkNodeB(PhysListB* list, PhysListNodeB* node)
{
    if (!node || Phys_CheckLockB_ltcg(list, node, list->lock))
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
