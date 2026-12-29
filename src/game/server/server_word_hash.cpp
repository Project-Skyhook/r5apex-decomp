// Server three-word seed line hash helper.
#include "tier0/platform.h"

namespace
{
FORCEINLINE u32 MixWord(u32 hash, u32 word)
{
    for (int i = 0; i < 4; ++i)
    {
        hash += u8(word);
        hash += hash << 10;
        hash ^= hash >> 6;
        word >>= 8;
    }
    return hash;
}
}

// @decomp va=0x140c40fc0 symbol=HashThreeWords_140C40FC0 status=cleaned name=HashThreeWords subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 HashThreeWords_140C40FC0(u32 a, u32 b, u32 c)
{
    u32 hash = MixWord(0, a);
    hash = MixWord(hash, c);
    hash = MixWord(hash, b);
    hash += hash << 3;
    hash ^= hash >> 11;
    hash += hash << 15;
    return hash;
}
