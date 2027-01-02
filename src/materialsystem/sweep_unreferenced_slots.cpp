#include <cassert>
#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

struct RenderPoolSlot
{
    u8 pad00[0x10];
    u8 flags;
    u8 pad11;
    u16 references;
    u8 pad14[6];
    u16 next;
    u8 pad1c[4];
};

struct RenderPool
{
    RenderPoolSlot** pages;
    u32 pad08;
    s32 layout;
    u16 head;
    u8 pad12[22];
};

extern "C" RenderPool g_Pools_163F15200[];
extern "C" void PagedPool_ReleaseSlot_1404171E0(s32 poolIdx, u16 slotIdx);

// @decomp va=0x140418420 symbol=Buckets_SweepUnref_140418420 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void Buckets_SweepUnref_140418420()
{
    RenderPool* pool = g_Pools_163F15200;
    u64 poolIndex = 0;
    u64 remaining = 6;
    do
    {
        u32 slotIndex = pool->head;
        while (slotIndex != 0xffffu)
        {
            const s32 layout = pool->layout;
            assert(layout >= 0);
            const s64 bits = static_cast<s32>(u32(layout) << 5);
            const auto slot = static_cast<u16>(slotIndex);
            const u64 pageIndex = static_cast<u64>(slot) >> (layout >> 27);
            const s64 offsetMask = WideOps::ThroughCarry(bits) >> 5;
            const u64 index = slot & offsetMask;
            RenderPoolSlot* page = PointerOps::ThroughSimd(pool->pages[pageIndex]);
            const auto offset = index * sizeof(RenderPoolSlot);
            const auto* data = reinterpret_cast<const u8*>(page);
            const bool unused = *reinterpret_cast<const u16*>(data + offset + 0x12) == 0;
            slotIndex = *reinterpret_cast<const u16*>(data + offset + 0x1a);
            if (unused && !(data[offset + 0x10] & 4))
                PagedPool_ReleaseSlot_1404171E0(static_cast<s32>(poolIndex), slot);
        }
        ++poolIndex;
        ++pool;
    } while (--remaining != 0);
}
