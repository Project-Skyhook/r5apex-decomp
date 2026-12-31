#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/client/entity_handle_lookup.h"

namespace
{
static FORCEINLINE void* Lookup(u32 handle)
{
    const u32 index = IndexOps::ThroughSimd(handle);
    if (index == ~0u)
        return nullptr;
    const auto& entry = ClientHandles::g_ClientEntList_141F33F58[u16(index)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x1409d5230 size=92 status=cleaned subsys=weapons_and_combat symbol=GetMoveParentOrOwner_1409D5230
extern "C" DECOMP_NOINLINE void* GetMoveParentOrOwner_1409D5230(u8* self)
{
    auto* selfRef = PointerOps::ThroughCarry(self);
    const u32 first = *reinterpret_cast<u32*>(self + 0x118);
    if (first != ~0u)
    {
        void* owner = Lookup(first);
        _ReadWriteBarrier();
        if (owner)
            return owner;
    }
    u32 h = *reinterpret_cast<u32*>(selfRef + 0x1300);
    return Lookup(h);
}
