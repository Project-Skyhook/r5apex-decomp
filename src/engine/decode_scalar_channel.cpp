#include "tier0/index_bits.h"
#include <string.h>
#include <cassert>
#include "tier0/platform.h"

namespace
{
// Channels have two header bytes followed by variable-length coefficient data.
static FORCEINLINE s16 Coefficient(const u8* channel, ptrdiff_t i)
{
    s16 value;
    memcpy(&value, channel + 2 + i * sizeof(value), sizeof(value));
    return value;
}

extern "C" const s8 g_ChannelIndexWidth_1412FC154[3];
extern "C" const float g_ChannelBias_1412FED60[3];
}

// @decomp va=0x1401c8c30 symbol=DecodeScalarChannel_1401C8C30 status=cleaned name=DecodeScalarChannel subsys=engine_core
extern "C" DECOMP_NOINLINE float DecodeScalarChannel_1401C8C30(const u8* channel, int sample, float scale)
{
    // The caller supplies a complete channel and a valid sample index.
    assert(sample >= 0);
    const int encoding = channel[0];
    switch (encoding)
    {
    case 0: return Coefficient(channel, sample) * scale;
    case 1:
    {
        s16 value = Coefficient(channel, 0);
        if (sample > 0)
        {
            const s8* residuals = reinterpret_cast<const s8*>(channel + 4);
            value += residuals[ptrdiff_t(sample) - 1];
        }
        return value * scale;
    }

    default:
    {
        const unsigned residualEncoding = (encoding - 2) / 6;
        const int order = IndexOps::ThroughCarry((encoding - 2) % 6);
        assert(channel[1] > 1 && residualEncoding < 3);
        const float reciprocal = 1.0f / (channel[1] - 1);
        float result = Coefficient(channel, 0);
        float power = 1.0f;
        for (unsigned i = 1; i <= static_cast<unsigned>(order); ++i)
        {
            power *= sample * reciprocal;
            result += Coefficient(channel, i) * power;
        }

        if (residualEncoding)
        {
            const int width = g_ChannelIndexWidth_1412FC154[residualEncoding];
            result -= g_ChannelBias_1412FED60[residualEncoding];
            const int position = sample * width;
            const s16 packed = Coefficient(channel, static_cast<unsigned>(order) + static_cast<ptrdiff_t>(position / 16) + 1);
            const u16 mask = static_cast<u16>((1 << width) - 1);
            const unsigned residual = static_cast<u16>(packed >> static_cast<u16>(position % 16)) & mask;
            result += static_cast<float>(static_cast<int>(residual * 2));
        }

        return result * scale;
    }
    }
}
