#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: FillChannels.
// ---------------------------------------------------------------------------

namespace
{
struct ChannelValue
{
    byte reserved[8];
    bool first;
    float value;
};
struct Channels
{
    float first[30];
    float second[30];
};
}

// @decomp va=0x1406c6290 symbol=FillChannels_1406C6290 status=cleaned name=FillChannels subsys=client_entities
extern "C" DECOMP_NOINLINE void FillChannels_1406C6290(Channels* channels, const ChannelValue* input)
{
    for (int i = 0; i < 30; ++i)
    {
        if (input->first)
            channels->first[i] = input->value;
        else
            channels->second[i] = input->value;
    }
}
