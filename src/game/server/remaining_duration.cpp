// @decomp-flags /fp:precise
#include "game/shared/effect_duration.h"

// @decomp va=0x140b9f680 symbol=GetRemainingDuration_140B9F680 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetRemainingDuration_140B9F680(u8* self)
{
    return EffectDuration::Remaining<0x664c, 0x5da0>(self);
}
