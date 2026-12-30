#include "tier0/platform.h"

namespace
{
struct BinkMovie
{
    byte reserved[0x38];
    u32 tracks;
};

struct VideoChannel
{
    byte reserved[0x30];
    BinkMovie* movie;
    byte pad38[0xd0 - 0x38];
    byte flags;
    byte padD1[0x1bc - 0xd1];
    float volume;
};

extern "C" __declspec(dllimport) u32 BinkGetTrackID(BinkMovie*, u32);
extern "C" __declspec(dllimport) void BinkSetVolume(BinkMovie*, u32, int);
extern "C" bool g_Muted_14B3836A6;
}

// @decomp va=0x1402ada10 symbol=ApplyMovieVolume_1402ADA10 status=cleaned name=ApplyMovieVolume subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyMovieVolume_1402ADA10(VideoChannel* channel)
{
    if (!channel->movie || g_Muted_14B3836A6 || (channel->flags & 4))
        return;

    int volume = static_cast<int>(channel->volume * 32768.0f);
    for (u32 i = 0; i != channel->movie->tracks; ++i)
    {
        u32 id = BinkGetTrackID(channel->movie, i);
        BinkSetVolume(channel->movie, id, volume);
    }
}
