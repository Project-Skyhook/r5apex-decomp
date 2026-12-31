#include "game/server/entity_handle_slot.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Owner
{
    byte pad[8];
    unsigned handle;
};
struct Hint
{
    byte pad[0xb68];
    unsigned owner;
};
}

// @decomp va=0x140efd750 symbol=TryClaimHint_140EFD750 status=cleaned name=TryClaimHint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool TryClaimHint_140EFD750(Hint* hint, Owner* owner)
{
    const unsigned handle = hint->owner;
    const u16 slot = static_cast<u16>(IndexOps::ThroughCarry(handle));
    Owner* previous = PointerOps::ThroughCarry(ServerHandles::ResolveSlot<Owner>(handle, slot));
    const u16 index = IndexOps::ThroughCarry(static_cast<u16>(handle));
    if (previous != owner && ServerHandles::ResolveSlot<Owner>(handle, index))
        return false;
    hint->owner = owner ? owner->handle : ~0u;
    return true;
}
