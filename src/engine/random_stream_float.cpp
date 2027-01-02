#include <intrin.h>
#include <emmintrin.h>
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct RandomStream
{
    byte reserved[0x18];
    u32* state;
};
}

// @decomp va=0x1402fbca0 symbol=NextFloat_1402FBCA0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE float NextFloat_1402FBCA0(RandomStream* stream)
{
    u32* state = stream->state;
    u32 aInput = _rotl(state[3] * 0x9DD9234Bu, 18);
    unsigned aBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(aInput)));
    u32 a = static_cast<u32>(aBits);
    u32 b = _rotl(state[4] * 0x2E1D2995u, 16);
    u32 c = _rotl(state[5] * 0x6D5E1711u, 15);
    state[3] = a;
    state[5] = c;
    state[4] = b;
    u32 bits = ((a + b + c) >> 9) | 0x3F800000u;
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(bits))) - 1.0f;
}
