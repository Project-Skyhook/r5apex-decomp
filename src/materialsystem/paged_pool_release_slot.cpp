#include "tier0/memalloc.h"

namespace
{
struct PoolSlot {
    u16 pad00;
    u16 count;
    u32 pad04;
    void** items;
    u8 pad10[0xa];
    u16 nextFree;
};

struct PagedPool {
    PoolSlot** pages;
    u32 pad08;
    s32 flags;
    u32 pad10;
    u16 freeHead;
    byte pad16[18];
};
static_assert(sizeof(PagedPool) == 40, "Pool stride");
extern "C" PagedPool g_Pools_163F15200[];
extern "C" void Pool_FreeIndex_140418FC0(PagedPool*, u16);
}

// @decomp va=0x1404171e0 size=287 status=cleaned subsys=rendering symbol=PagedPool_ReleaseSlot_1404171E0
extern "C" DECOMP_NOINLINE void PagedPool_ReleaseSlot_1404171E0(s32 poolIdx, u16 slotIdx) {
    PagedPool* pool = &g_Pools_163F15200[poolIdx];
    s32 flags = pool->flags;
    u32 pageShift = flags >> 27;
    s64 pageMask = static_cast<s64>(static_cast<s32>(static_cast<u32>(flags) << 5)) >> 5;
    PoolSlot* slot = &pool->pages[slotIdx >> pageShift][slotIdx & pageMask];
    size_t count = slot->count;
    for (size_t i = 0; i < count; ++i) {
        void* obj = slot->items[i];
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void (__fastcall*)(void*)>(vtbl[2])(obj);
            slot->items[i] = nullptr;
        }
    }
    auto* alloc = MemAlloc_Get();
    alloc->FreeImpl(slot->items);
    slot->items = nullptr;
    Pool_FreeIndex_140418FC0(pool, slotIdx);
    s32 flags2 = pool->flags;
    u32 shift2 = flags2 >> 27;
    s64 mask2 = static_cast<s64>(static_cast<s32>(static_cast<u32>(flags2) << 5)) >> 5;
    pool->pages[slotIdx >> shift2][slotIdx & mask2].nextFree = pool->freeHead;
    pool->freeHead = slotIdx;
}
