// Rendering allocator: allocates a block of a given order from a buddy pool.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BuddyPool
{
    byte reserved[0x14];
    u32 bitmapWords;
    u32 baseShift;
};

struct FreeBlock
{
    u32 next;
    u32 previous;
};
}

// @decomp va=0x14043c290 symbol=BuddyPool_AllocateOrder_14043C290 status=cleaned name=BuddyPool_AllocateOrder subsys=rendering
extern "C" DECOMP_NOINLINE FreeBlock* BuddyPool_AllocateOrder_14043C290(BuddyPool* pool, u32 order)
{
    auto* base = reinterpret_cast<byte*>(pool);
    u32& first = reinterpret_cast<u32*>(base + 0x1c)[order];
    auto* bitmap = reinterpret_cast<u64*>(base + (size_t(pool->bitmapWords) + 8) * 4);
    u32 index = first;
    if (index)
    {
        const u32 shift = pool->baseShift - order;
        auto* block = reinterpret_cast<FreeBlock*>(base + (index << shift));
        first = block->next;
        if (first)
            reinterpret_cast<FreeBlock*>(base + (first << shift))->previous = 0;
        const u32 bit = (1u << order) - 2 + (index | 1);
        bitmap[bit >> 6] ^= 1ull << (bit & 63);
        return block;
    }
    if (order == 1)
        return nullptr;
    auto* block = BuddyPool_AllocateOrder_14043C290(pool, order - 1);
    if (block)
    {
        const u32 shift = pool->baseShift - order;
        const auto child = static_cast<u32>((reinterpret_cast<byte*>(block) - base) >> shift);
        const u32 bit = (1u << order) - 2 + (child & ~1u);
        bitmap[bit >> 6] |= 3ull << (bit & 63);
        index = child + 1;
        auto* sibling = reinterpret_cast<FreeBlock*>(base + (index << shift));
        sibling->next = 0;
        sibling->previous = 0;
        first = index;
    }
    return block;
}

