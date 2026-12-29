// Source Engine codecs/miles: releases six consecutive channel handle/buffer slots.
#include "tier0/platform.h"

extern "C" void ReleaseHandle_141048940(void*);
extern "C" void ReleaseBuffer_141048CE0(void*);

static FORCEINLINE void ReleaseChannel(u8* channel)
{
    ReleaseHandle_141048940(channel);
    ReleaseBuffer_141048CE0(channel + 8);
}

// @decomp va=0x141048c30 symbol=ReleaseChannels_141048C30 status=cleaned name=ReleaseChannels subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void ReleaseChannels_141048C30(u8* self)
{
    ReleaseChannel(self + 0x310);
    ReleaseChannel(self + 0x280);
    ReleaseChannel(self + 0x1d0);
    ReleaseChannel(self + 0x140);
    ReleaseChannel(self + 0xb0);
    ReleaseChannel(self + 0x20);
}
