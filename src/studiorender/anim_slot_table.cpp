#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AnimSlot
{
    u64 f00;       // +0x00
    u64 f08;       // +0x08
    u64 f10;       // +0x10
    u64 f18;       // +0x18
    u64 f20;       // +0x20
    u64 f28;       // +0x28
    u32 f30;       // +0x30
    u32 f34;       // +0x34
    void* owner;   // +0x38
};
static_assert(sizeof(AnimSlot) == 0x40, "AnimSlot");

struct AnimSlotTable
{
    u8 pad0[0x20];
    AnimSlot* slots; // +0x20
    u8 pad28[0x10];
    s32 capacity;           // +0x38
    u8 pad3c[0x14];
    void* lock;            // +0x50
};

struct AnimSlotOwner
{
    u8 pad0[0x08];
    void* ref08;   // +0x08
    u8 pad10[0x2e];
    u16 slotIdx;   // +0x3e
};

extern "C" AnimSlotTable g_animSlotTable_14C01BAA0; // 0x14c01baa0
extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(void* lock); // 0x141296960
    __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock); // 0x141296968
    s32 RFixedArray_FindSlot_1404363F0(AnimSlotTable* tbl);       // 0x1404363f0
    void AnimSlotTable_Grow_1402EE270(AnimSlotTable* tbl, s32 newCap, bool flag); // 0x1402ee270
}

}

// Grow the slot table under lock only when it is full.
// @decomp va=0x1407f1510 symbol=AnimSlot_Alloc_1407F1510 status=cleaned name=AllocAnimSlot subsys=animation
extern "C" DECOMP_NOINLINE void AnimSlot_Alloc_1407F1510(AnimSlotOwner* self)
{
    void* ref = self->ref08;
    s32 idx = RFixedArray_FindSlot_1404363F0(&g_animSlotTable_14C01BAA0);
    if (idx == -1)
    {
        s32 cap = g_animSlotTable_14C01BAA0.capacity;
        const s32 newCap = cap + 200;
        AcquireSRWLockExclusive(&g_animSlotTable_14C01BAA0.lock);
        bool bForce = true;
        AnimSlotTable_Grow_1402EE270(&g_animSlotTable_14C01BAA0, newCap, bForce);
        ReleaseSRWLockExclusive(&g_animSlotTable_14C01BAA0.lock);
        idx = RFixedArray_FindSlot_1404363F0(&g_animSlotTable_14C01BAA0);
    }

    u16 slotId = (u16)(idx & 0x7fff);
    AnimSlot* slot = &g_animSlotTable_14C01BAA0.slots[slotId];
    slot->f00 = 0;
    slot->f08 = 0;
    slot->f10 = 0;
    slot->f18 = 0;
    slot->f20 = 0;
    slot->f28 = 0;
    slot->f30 = 0;
    _ReadWriteBarrier();
    slot->owner = ref;
    slot->f34 = 0xffff0001u;
    self->slotIdx = slotId;
}
