// @decomp-flags /d2SSAOptimizer-
#include "game/client/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

extern "C" void Func_14061DF10(u8*);
extern "C" void Status_Notify_14089E300(u8*, bool, int);

// @decomp va=0x14089bc50 symbol=StatusEffect_OnOwnerChanged_14089BC50 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void StatusEffect_OnOwnerChanged_14089BC50(u8* self, int mode)
{
    u32 handle = *reinterpret_cast<const u32*>(self + 0x424);
    u8* owner = ClientHandles::ResolveByIndex(handle);
    if (!owner)
        return;
    if (mode == 1)
        *reinterpret_cast<u8**>(owner + 0x9d0) = self - 0x18;
    Func_14061DF10(self);
    Status_Notify_14089E300(PointerOps::ThroughCarry(owner), true, 0);
}
