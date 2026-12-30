// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/entity_acceleration.h"

extern "C" EntityEntry<48> g_EntityList_14241F1A8[];
extern "C" float GetTime_140BF3260(u8*);

static DECOMP_NOINLINE float GetEntOrFallbackFloat_140BF3340(u8* self)
{
    return ReadDistance(self, g_EntityList_14241F1A8, 0x6ECC, 0x1714, 0x1A10, 0x5F08);
}

// @decomp va=0x140bf33b0 symbol=ComputeAccelFromTime_140BF33B0 status=cleaned name=ComputeAccelFromTime subsys=particles
extern "C" DECOMP_NOINLINE float ComputeAccelFromTime_140BF33B0(u8* self)
{
    float t = GetTime_140BF3260(self);
    if (t <= 0.0f)
        return 0.0f;
    float d = GetEntOrFallbackFloat_140BF3340(self);
    return static_cast<float>(2.0 * d / (t * t));
}
