#include "game/server/entity_slot_handle.h"
#include "tier0/pointer_bits.h"

namespace
{
struct GrappleEntity
{
    u8 reserved[8];
    ServerHandles::SlotHandle handle;
};
struct GrappleState
{
    struct Methods { void (*Changed)(GrappleState*, ServerHandles::SlotHandle*); }* methods;
    u8 reserved0[0x60];
    ServerHandles::SlotHandle target;
    u8 reserved1[0x14];
    bool enabled;
};
struct GrapplePlayer
{
    u8 reserved[0x6738];
    GrappleState link;
};
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140bf8a40 size=144 status=cleaned subsys=server_and_world symbol=GrapplePlayer_SetTarget_140BF8A40
extern "C" DECOMP_NOINLINE void GrapplePlayer_SetTarget_140BF8A40(GrapplePlayer* self, const GrappleEntity* target)
{
    if (!self->link.enabled)
    {
        Warning_1408DDB70("Grapple is not active");
        return;
    }
    auto* handle = PointerOps::ThroughCarry(&self->link.target);
    if (reinterpret_cast<GrappleEntity*>(handle->Resolve<false>()) == target)
        return;
    auto* link = reinterpret_cast<GrappleState*>(reinterpret_cast<u64>(handle) - offsetof(GrappleState, target));
    link->methods->Changed(link, handle);
    if (target)
        handle->index = target->handle.index;
    else
        handle->index = ~0u;
}
