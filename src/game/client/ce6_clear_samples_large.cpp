#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClearSamples.
// ---------------------------------------------------------------------------

namespace
{
struct Sample
{
    byte pad[28];
    bool valid;
    int values[6];

    void Reset()
    {
        valid = false;
        values[0] = values[1] = values[2] = values[3] = values[4] = values[5] = 0;
    }
};
struct SampleState
{
    byte pad[0x30];
    byte active;
    byte reserved[27];
    Sample samples[6];
    byte tail[4];
    int count;
};
static_assert(offsetof(SampleState, count) == 0x1a0, "Sample state size");
}

// @decomp va=0x140898f30 symbol=ClearSamples_140898F30 status=cleaned name=ClearSamples subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearSamples_140898F30(SampleState* state)
{
    if (state->count)
    {
        state->samples[0].Reset();
        state->samples[1].Reset();
        state->samples[2].Reset();
        state->samples[3].Reset();
        state->samples[4].Reset();
        state->samples[5].Reset();
    }
    state->count = 0;
    state->active = 0;
}
