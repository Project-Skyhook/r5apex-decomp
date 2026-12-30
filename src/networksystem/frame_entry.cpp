#include "tier0/platform.h"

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

// @decomp va=0x1402f67a0 symbol=AdvanceFrameEntry status=cleaned subsys=network
extern "C" DECOMP_NOINLINE int AdvanceFrameEntry(Stream* stream, u64 left, u64 right)
{
    Entry* entry = &stream->entries[stream->index];
    entry->frame = stream->frame;
    if (++stream->index == stream->limit)
        return 0;
    entry[1].frame = stream->frame;
    entry[1].type = entry->type;
    entry[1].state = 0;
    entry[1].left = left;
    entry[1].right = right;
    entry[1].first = 0xff;
    entry[1].second = 0xff;
    return 1;
}
