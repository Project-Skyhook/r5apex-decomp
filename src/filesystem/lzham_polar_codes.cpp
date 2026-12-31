#include "tier0/platform.h"
#include <intrin.h>

#pragma intrinsic(_BitScanReverse)

namespace
{
struct PolarSymFreq
{
    u16 freq;
    u16 sym;
};

static FORCEINLINE u32 TotalBits(u32 v)
{
    unsigned long l = 0;
    if (_BitScanReverse(&l, v))
        l++;
    return l;
}
} // namespace

// Polar coding takes up to 1024 symbols sorted by positive frequency.
// The 16-bit frequencies keep the sum and its next power of two in range.
// @decomp va=0x14037aca0 symbol=GeneratePolarCodes_14037ACA0 size=356 status=cleaned name=generate_polar_codes subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void GeneratePolarCodes_14037ACA0(u32 numSyms, const PolarSymFreq* pSyms, u8* pCodesizes, u32& maxCodeSize)
{
    u32 weights[1024];

    u32 totalFreq = 0;
    u32 sumWeights = 0;
    for (u32 i = 0; i < numSyms; ++i)
    {
        u32 freq = pSyms[numSyms - 1 - i].freq;
        totalFreq += freq;
        u32 w = 1u << (TotalBits(freq) - 1);
        weights[i] = w;
        sumWeights += w;
    }

    u32 target = 1 << (TotalBits(totalFreq) - 1);
    if (target < totalFreq)
        target <<= 1;

    u32 start = 0;
    while (sumWeights < target && start < numSyms)
    {
        for (u32 i = start; i < numSyms; ++i)
        {
            u32 w = weights[i];
            if (sumWeights + w <= target)
            {
                sumWeights += w;
                weights[i] = w * 2;
                if (sumWeights == target)
                    break;
            }
            else
            {
                start = i + 1;
            }
        }
    }

    u32 maxLen = 0;
    u32 targetBits = TotalBits(target);
    u32 i = 0;
    if (numSyms)
    {
        for (; i < numSyms; ++i)
        {
            u32 len = targetBits - TotalBits(weights[i]);
            if (len >= maxLen)
                maxLen = len;
            pCodesizes[pSyms[numSyms - 1 - i].sym] = static_cast<u8>(len);
        }
        maxCodeSize = maxLen;
    }
    else
    {
        maxCodeSize = 0;
    }
}
