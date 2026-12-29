// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Frame
{
    float base;
    u16 first;
    byte reserved[0x1a];
};

struct Sample
{
    int channel;
    float delta;
};

struct SampleTrack
{
    byte reserved[0x50];
    const Frame* frames;
    const Sample* samples;
};

extern "C" SampleTrack* g_SampleTracks[];
extern "C" u32 FindSampleFrame_1402F4BC0(const SampleTrack*, float);

FORCEINLINE float ChannelDelta(const SampleTrack* track, const Frame* frame, int channel)
{
    const u16 last = frame[1].first;
    for (u16 i = frame->first; i < last; ++i)
    {
        if (track->samples[i].channel == channel)
            return track->samples[i].delta;
    }
    return 0.0f;
}
}

// @decomp va=0x1402f5060 symbol=GetChannelSample_1402F5060 status=matched name=sub_1402f5060 subsys=network
extern "C" DECOMP_NOINLINE float GetChannelSample_1402F5060(int channel, float time, u16 trackIndex)
{
    const auto* track = g_SampleTracks[trackIndex];
    const u32 frameIndex = FindSampleFrame_1402F4BC0(track, time);
    const auto* frame = track->frames + frameIndex;
    return ChannelDelta(track, frame, channel) + frame->base;
}
