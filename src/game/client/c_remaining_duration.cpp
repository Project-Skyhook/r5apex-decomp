// @decomp-flags /fp:precise
#include "game/shared/effect_duration.h"

// @decomp va=0x14081ade0 symbol=GetRemainingDuration_14081ADE0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE float GetRemainingDuration_14081ADE0(u8* self)
{
    return EffectDuration::Remaining<0x268c, 0x1d00>(self);
}
