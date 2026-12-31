#include "game/server/animation_layer.h"
#include "tier0/pointer_bits.h"

// @decomp va=0x140b43520 symbol=ResetAnimationLayer_140B43520 status=cleaned name=ResetAnimationLayer subsys=particles
extern "C" DECOMP_NOINLINE void ResetAnimationLayer_140B43520(u8* self, s32 idx, u8* owner)
{
    auto* layers = reinterpret_cast<ServerOverlay::Layer*>(self + 0x11f8);
    int slot = idx;
    if (slot == -1)
        slot = 0;
    ServerOverlay::NetworkStateChanged(self);
    ServerOverlay::InitLayer_140B424B0(PointerOps::ThroughCarry(layers) + slot, idx, owner);
}
