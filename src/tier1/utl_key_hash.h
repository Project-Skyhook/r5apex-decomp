#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace UtlKeyHash
{
static FORCEINLINE u32 MixWord(u32 word)
{
    return _rotl(word * 0xcc9e2d51u, 15) * 0x1b873593u;
}

static FORCEINLINE u32 HashKey(u64 key)
{
    u32 hash = (_rotl(MixWord(static_cast<u32>(key)), 13) + 0xfaddaf14u) * 5;
    hash ^= MixWord(static_cast<u32>(key >> 32));
    hash = (_rotl(hash, 13) + 0xfaddaf14u) * 5;
    hash ^= 8;
    hash = (hash ^ (hash >> 16)) * 0x85ebca6bu;
    hash = (hash ^ (hash >> 13)) * 0xc2b2ae35u;
    return hash ^ (hash >> 16);
}
}
