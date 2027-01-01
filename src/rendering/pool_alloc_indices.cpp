#include "tier0/platform.h"
#include <intrin.h>

extern "C" u64** g_FreePages_167200588;
extern "C" u16 g_FreeBase_141322F68;
extern "C" u64 g_FreeMask_167200568[];

// @decomp va=0x140412c50 symbol=Pool_AllocIndices status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE u64 Pool_AllocIndices(u16* out, u64 maxCount, u64 pageIndex)
{
    u64* page = g_FreePages_167200588[pageIndex];
    u64 count = 0;
    union { u16 offset; u64 offsetBits; };
    offset = g_FreeBase_141322F68;
    u64 base = pageIndex << 7;
    u64 word = 0;
    do
    {
        u64 free = ~page[word];
        if (free)
        {
            do
            {
                const u64 bit = __popcnt64((free - 1) & ~free);
                free -= 1ull << static_cast<u32>(bit);
                _WriteBarrier();
                out[count++] = static_cast<u16>(bit + offset + base);
                if (count == maxCount)
                {
                    page[word] = ~free;
                    return count;
                }
            } while (free);
            page[word] = ~0ull;
        }
        base += 64;
    } while (++word < 2);

    const u32 narrowPage = static_cast<u32>(pageIndex);
    g_FreeMask_167200568[narrowPage >> 6] &= ~(1ull << (narrowPage & 63u));
    return count;
}
