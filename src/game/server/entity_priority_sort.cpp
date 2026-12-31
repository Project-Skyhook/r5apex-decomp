#include "game/server/entity_slot_handle.h"

namespace
{
using ServerHandles::SlotHandle;

struct SortEntity
{
    u8 reserved[0x58];
    s16 index;
};
struct SortEntry
{
    s32 priority;
    SlotHandle handle;
};
}

// @decomp va=0x140bd55e0 size=130 status=cleaned subsys=server_and_world symbol=SortEntry_Compare_140BD55E0
extern "C" DECOMP_NOINLINE bool SortEntry_Compare_140BD55E0(const SortEntry* a, const SortEntry* b)
{
    const s32 left = a->priority;
    const s32 right = b->priority;
    if (left != right)
        return left > right;
    const s16 aIndex = reinterpret_cast<const SortEntity*>(a->handle.Resolve<false>())->index;
    const int aKey = aIndex != -1 ? aIndex : 0;
    const s16 bIndex = reinterpret_cast<const SortEntity*>(b->handle.Resolve<false>())->index;
    const int bKey = bIndex != -1 ? bIndex : 0;
    return aKey > bKey;
}
