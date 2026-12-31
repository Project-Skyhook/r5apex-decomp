#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct NPC
{
    byte reserved[0x5f04];
    u32 firstTarget;
    u32 secondTarget;
};

static FORCEINLINE byte* Lookup(u32 handle)
{
    if (!EntityHandles::IsAssigned(handle))
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return entry.serial == IndexOps::ThroughCarry(handle) >> 16 ? entry.entity : nullptr;
}
}


// @decomp va=0x140ec0ba0 symbol=ClearDeletedNavigationTarget_140EC0BA0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearDeletedNavigationTarget_140EC0BA0(NPC* npc, byte* target)
{
    auto* self = PointerOps::ThroughCarry(npc);
    if (target == Lookup(self->firstTarget))
        self->firstTarget = ~0u;
    if (target == Lookup(self->secondTarget))
        self->secondTarget = ~0u;
}
