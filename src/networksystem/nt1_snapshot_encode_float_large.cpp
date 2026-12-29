// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: EncodeSnapshotFloat implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Encoding
{
    int type;
    int bits;
    byte reserved[8];
    float low;
    float high;
    byte pad[0x38];
    float scale;
    byte pad2[4];
    int flags;
};

struct SnapshotWords
{
    u32* words;
    int capacity;
    u32 count;
};

extern "C" bool EncodeSpecialSnapshotFloat_140338B90(const Encoding*, int, float, SnapshotWords*);
}

// @decomp va=0x140338d70 symbol=EncodeSnapshotFloat_140338D70 status=cleaned name=EncodeSnapshotFloat subsys=network
extern "C" DECOMP_NOINLINE void EncodeSnapshotFloat_140338D70(const void* info, float value, void* buffer)
{
    const auto* encoding = static_cast<const Encoding*>(info);
    auto* output = static_cast<SnapshotWords*>(buffer);
    if (EncodeSpecialSnapshotFloat_140338B90(encoding, encoding->flags, value, output))
        return;

    u32 encoded;
    const float low = encoding->low;
    if (value < low)
        encoded = 0;
    else
    {
        const float high = encoding->high;
        if (value > high)
        {
            encoded = (1u << encoding->bits) - 1;
            if ((encoding->flags & 0x40008) == 0x40008 && (value - high) * encoding->scale > 0.5f)
                encoded = 0;
        }
        else
        {
            encoded = static_cast<u32>(_mm_cvtss_si64(_mm_set_ss((value - low) * encoding->scale)));
        }
    }

    output->words[output->count++] = encoded;
}
