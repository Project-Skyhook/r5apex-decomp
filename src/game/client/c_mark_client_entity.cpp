#include "tier0/index_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct MarkableEntity
{
    byte pad00[8];
    u32 handle;
    byte pad0c[0xCDC - 0xC];
    byte marked;
};

struct HandleList
{
    u32* items;
    s64 capacity;
    s64 growSize;
    s32 count;
};
extern "C" HandleList g_Handles_164C68C80;
extern "C" void GrowHandles_1401E9C50(HandleList*, s64);
}

// @decomp va=0x14087a7f0 symbol=MarkClientEntity_14087A7F0 status=cleaned name=MarkClientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void MarkClientEntity_14087A7F0(MarkableEntity* entity)
{
    MarkableEntity* saved = PointerOps::ThroughSimd(entity);
    if (entity->marked)
        return;
    {
        auto& queue = g_Handles_164C68C80;
        const s32 index = queue.count;
        const u32 handle = *PointerOps::ThroughSimd(&entity->handle);
        const s64 extra = static_cast<s64>(index + 1) - queue.capacity;
        if (extra > 0)
            GrowHandles_1401E9C50(&queue, extra);
        u32 next;
        _addcarry_u32(0, static_cast<u32>(queue.count), 1, &next);
        queue.count = static_cast<s32>(next);
        queue.items[index] = IndexOps::ThroughCarry(handle);
    }
    saved->marked = 1;
}
