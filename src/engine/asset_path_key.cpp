#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

static FORCEINLINE u32 ZeroBytes(u32 word)
{
    return (word - 0x01010101u) & ~word & 0x80808080u;
}

// @decomp va=0x14046cd80 symbol=ComputeAssetPathKey status=cleaned name=ComputeAssetPathKey subsys=engine_core
extern "C" DECOMP_NOINLINE u64 ComputeAssetPathKey(const char* path)
{
    u32 length;
    _addcarry_u32(0, 0, 0, &length);
    u64 key = 0;
    for (;;)
    {
        u32 word;
        memcpy(&word, path, sizeof(word));
        u32 terminators = ZeroBytes(word);
        u32 valid = (terminators - 1) ^ terminators;
        word &= valid;

        // A byte following a separator can borrow from its neighbor.
        u32 separators = word ^ 0x5c5c5c5cu;
        u32 matches = ZeroBytes(separators);
        u32 mask = matches & (0u - matches);
        if (matches != mask)
        {
            for (u32 lane = 0xff000000; lane; lane >>= 8)
            {
                if (!(separators & lane))
                    mask |= lane & 0x80808080u;
            }
        }
        word -= (mask >> 7) * 45;
        u64 chunk = (u64(word & 0xdfdfdfdfu) * 0xfb8c4d96501ull) >> 24;
        u64 prefix = key * 0x633d5f1;
        if (terminators)
        {
            unsigned long bit;
            int last = _BitScanReverse(&bit, valid) ? int(bit) : -1;
            return (length + last / 8) * 0xff51afd7ed558ccdull + prefix + chunk;
        }
        key = prefix + chunk;
        path += 4;
        length += 4;
        key ^= key >> 61;
    }
}
