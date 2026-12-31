// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"

static FORCEINLINE bool IsBitSet(const u8* bits, s32 bit)
{
    const auto index = __ull_rshift(static_cast<u32>(bit), 3);
    const auto mask = static_cast<u8>(1ull << (static_cast<u8>(bit) & u64{7}));
    return (bits[index] & mask) != 0;
}

// @decomp va=0x1402cfa00 symbol=BitVec_FindNextSet status=cleaned name=BitVec_FindNextSet subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall BitVec_FindNextSet(const u8* bits, s32 bit, s32 maxBit)
{
    while (bit <= maxBit && (bit & 7) != 0)
    {
        if (IsBitSet(bits, bit))
            return bit;
        ++bit;
    }
    s32 byteIdx = static_cast<s32>(static_cast<u64>(bit) >> 3);
    while (bit <= maxBit && bits[byteIdx] == 0)
    {
        ++byteIdx;
        bit += 8;
    }
    if (bit <= maxBit && bits[byteIdx] != 0)
    {
        do
        {
            if (IsBitSet(bits, bit))
                return bit;
            ++bit;
        } while (bit <= maxBit);
    }
    return -1;
}
