// @decomp-flags /Ob1
#include "tier0/pointer_bits.h"
#include "game/server/entity_slot_handle.h"
#include <intrin.h>

namespace
{
extern "C" void UTIL_Remove_140e37010(void*);
}

// @decomp va=0x140ccb200 symbol=Entity_CleanupFlaggedChild_140CCB200 status=cleaned name=Entity_CleanupFlaggedChild subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_CleanupFlaggedChild_140CCB200(byte* self)
{
    auto* flags = PointerOps::ThroughCarry(reinterpret_cast<u32*>(self + 0x234));
    if (!(reinterpret_cast<const byte*>(flags)[3] & 1))
        return;

    const auto& handle = *reinterpret_cast<ServerHandles::SlotHandle*>(self + 0x5c0);
    if (auto* child = handle.Resolve<false>())
        UTIL_Remove_140e37010(child + 0x40);

    const u32 updated = static_cast<u32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(*flags))) & ~(1u << 24);
    if (*flags != updated)
    {
        auto* object = PointerOps::ThroughCarry(reinterpret_cast<byte*>(flags) - 0x234);
        using Change = void (*)(byte*, u32*);
        const auto* methods = *reinterpret_cast<Change**>(object);
        methods[0x6f8 / 8](object, flags);
        *flags = updated;
    }
}
