// Source Network System: 64-bit word bitset scan helper

#include "tier0/platform.h"

extern "C" {

// Returns true if any bit in the first numBits of pWords is set, scanning
// ceil(numBits / 64) 64-bit words via bitwise OR reduction.
// @decomp va=0x140302440 symbol=Bitset_IsAnySet64 status=cleaned name=Bitset_IsAnySet64 subsys=network
bool Bitset_IsAnySet64(const u64* pWords, u32 numBits)
{
    u32 numWords = (numBits + 63) >> 6;
    u64 acc = 0;
    for (u32 i = 0; i < numWords; ++i)
        acc |= pWords[i];
    return acc != 0;
}

} // extern "C"
