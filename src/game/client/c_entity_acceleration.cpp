// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/entity_acceleration.h"

extern "C" EntityEntry<32> g_EntityList_141F33F58[];
extern "C" float GetTime_140868750(u8*);

static DECOMP_NOINLINE float GetEntOrFallbackFloat_140868820(u8* self)
{
    return ReadDistance(self, g_EntityList_141F33F58, 0x2C7C, 0x1720, 0x1AA0, 0x2240);
}

// @decomp va=0x140868890 symbol=ComputeAccelFromTime_140868890 status=cleaned name=ComputeAccelFromTime subsys=client_entities
extern "C" DECOMP_NOINLINE float ComputeAccelFromTime_140868890(u8* self)
{
    float t = GetTime_140868750(self);
    if (t <= 0.0f)
        return 0.0f;
    float d = GetEntOrFallbackFloat_140868820(self);
    return static_cast<float>(2.0 * d / (t * t));
}
