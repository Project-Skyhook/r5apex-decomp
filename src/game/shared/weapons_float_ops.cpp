// @decomp-flags /fp:precise
// Source Engine: Returns the later of two weapon float timestamp fields.
#include "tier0/platform.h"

// @decomp va=0x140a58ec0 symbol=GetLatestTime_140A58EC0 status=cleaned name=Weapon_GetLatestTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetLatestTime_140A58EC0(const u8* self)
{
    const float* times = reinterpret_cast<const float*>(self + 0x1308);
    return (times[0] > times[1] ? times[0] : times[1]);
}
