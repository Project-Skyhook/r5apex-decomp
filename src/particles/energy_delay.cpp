// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityInputs
{
struct DirtyTable
{
    byte reserved[0x40];
    short flags[0x8000];
};

struct Globals
{
    byte header[0x10];
    float curtime;
    byte timing[0x28 - 0x14];
    float gameTime;
    byte state[0x78 - 0x2c];
    DirtyTable* dirty;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity
{
    byte base[0x58];
    short index;

    byte pad[0x15f0 - 0x5a];
    float endTime;
};
}

using namespace EntityInputs;

// @decomp va=0x140b591e0 symbol=SetEnergyDelay_140B591E0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void SetEnergyDelay_140B591E0(Entity* self, float value)
{
    auto* globals = gpGlobals_14D4EC368;
    const __m128 input = _mm_set_ss(value);
    const __m128 zeroA = _mm_xor_ps(input, input);
    const __m128 zeroB = _mm_xor_ps(input, input);
    const __m128 scalar = _mm_move_ss(zeroA, input);
    const __m128 clamped = _mm_max_ss(_mm_move_ss(scalar, zeroB), scalar);
    const float old = self->endTime;
    const float end = _mm_cvtss_f32(clamped) + globals->gameTime;
    if (old == end)
        return;

    const short index = self->index;
    if (index != -1)
        _InterlockedOr16(&globals->dirty->flags[index], 0x200);
    self->endTime = end;
}
