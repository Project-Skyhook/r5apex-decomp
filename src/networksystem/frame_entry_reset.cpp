#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    u16 type;
    u8 first;
    u8 second;
    u32 frame;
    u64 state;
    u64 left;
    u64 right;
};
struct Stream
{
    Entry* entries;
    u32 index;
    u32 limit;
    byte pad10[0x30];
    u32 frame;
};
}

// @decomp va=0x1402f6740 symbol=ResetFrameEntry status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void ResetFrameEntry(Stream* stream)
{
    const auto index = stream->index;
    auto* entries = stream->entries;
    const u32 stamp = stream->frame;
    const auto frameIndex = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(index)));
    if (entries[frameIndex].frame != stamp)
        return;
    entries[index].left = 0;
    entries[stream->index].right = 0;
    entries[stream->index].state = 0;
    entries[stream->index].second = 0xff;
    entries[stream->index].first = 0xff;
}
