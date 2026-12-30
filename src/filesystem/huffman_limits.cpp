#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// The encoder supplies a complete Huffman tree with lengths up to 34 bits.
// Preserve symbol order within each length when limiting codes to 16 bits.
// @decomp va=0x14037ae10 symbol=LimitCodeLengths_14037AE10 size=1262 status=cleaned name=LimitCodeLengths subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LimitCodeLengths_14037AE10(u32 count, byte* lengths)
{
    if (!count || count > 1024)
        return false;

    u32 histogram[35];
    u32 starts[35];
    byte sorted[1024];
    memset(histogram, 0, sizeof(histogram));
    bool overLimit = false;
    for (u32 i = 0; i < count; ++i)
    {
        ++histogram[lengths[i]];
        if (lengths[i] > 16)
            overLimit = true;
    }
    if (!overLimit)
        return true;

    u32 used = 0;
    for (u32 n = 1; n <= 34; ++n)
    {
        starts[n] = used;
        used += histogram[n];
    }
    if (used < 2 || used > 1024)
        return true;

    u32 symbols;
    _addcarry_u32(0, 0, used, &symbols);
    if (symbols > 65536u)
        return false;

#pragma loop(no_vector)
    for (u32 n = 17; n <= 34; ++n)
        histogram[16] += histogram[n];

    u32 space = 0;
    for (u32 n = 1; n <= 16; ++n)
        space = (space << 1) + histogram[n];
    if (space == 65536)
        return true;

    while (space != 65536)
    {
        --histogram[16];
        u32 n;
        for (n = 15; n; --n)
        {
            if (histogram[n])
            {
                --histogram[n];
                histogram[n + 1] += 2;
                break;
            }
        }
        if (!n)
            return false;
        --space;
    }

    byte* output = sorted;
    for (u32 n = 1; n <= 16; ++n)
    {
        if (histogram[n])
        {
            memset(output, n, histogram[n]);
            output += histogram[n];
        }
    }

    for (u32 i = 0; i < count; ++i)
    {
        if (lengths[i])
        {
            u32 index = starts[lengths[i]]++;
            lengths[i] = sorted[index];
        }
    }
    return true;
}
