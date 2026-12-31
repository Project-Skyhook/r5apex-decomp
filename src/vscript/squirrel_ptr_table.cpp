#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <new>

namespace
{
struct MemAllocIface
{
    void** vtbl;
};

struct SQPtrTable
{
    u8     pad_00[0x4410];
    s32    poolIdx; // +0x4410
    u32    pad4414;
    void** items;   // +0x4418
    u32    count;   // +0x4420
    u32    cap;     // +0x4424
};
static_assert(offsetof(SQPtrTable, poolIdx) == 0x4410, "poolIdx");
static_assert(offsetof(SQPtrTable, items) == 0x4418, "items");
static_assert(offsetof(SQPtrTable, count) == 0x4420, "count");
static_assert(offsetof(SQPtrTable, cap) == 0x4424, "cap");

extern "C"
{
    extern MemAllocIface* g_pMemAlloc_14D40B538;
    extern u64            g_PoolBytes_14D4F3900[];
    extern u64            g_TotalBytes_14D4F38F8;
    void* MemAlloc_Get_140462930(void);
}
}

// @decomp va=0x141086110 symbol=SQPtrTable_Intern_141086110 status=cleaned name=SQFuncState::InternPtr subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQPtrTable_Intern_141086110(SQPtrTable* self, void* item)
{
    s32 count = self->count;
    self = PointerOps::ThroughCarry(self);
    for (u32 i = 0; static_cast<s32>(i) < count; ++i)
    {
        if (self->items[i] == item)
            return static_cast<s32>(i);
    }
    u32 cap = self->cap;
    if (cap <= static_cast<u32>(count))
    {
        u32 newCap = (static_cast<u32>(count) * 2) ? (static_cast<u32>(count) * 2) : 4;
        void** old = self->items;
        u32 oldBytes = cap * 8;
        u32 newBytes = newCap * 8;
        g_PoolBytes_14D4F3900[self->poolIdx] += static_cast<s64>(newBytes) - static_cast<s64>(oldBytes);
        g_TotalBytes_14D4F38F8 += static_cast<s64>(newBytes) - static_cast<s64>(oldBytes);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = static_cast<MemAllocIface*>(MemAlloc_Get_140462930());
        self->items = static_cast<void**>(
            reinterpret_cast<void* (*)(void*, void*, u64)>(g_pMemAlloc_14D40B538->vtbl[3])(
                g_pMemAlloc_14D40B538, old, newBytes));
        self->cap = newCap;
    }
    new (self->items + self->count++) void*(item);
    return count;
}
