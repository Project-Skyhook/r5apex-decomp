// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <cfloat>
#include <utility>

namespace
{
#pragma pack(push, 4)
struct Limits
{
    float maxima[3], minima[3];

    FORCEINLINE void Clear() volatile
    {
        maxima[0] = -FLT_MAX;
        maxima[1] = -FLT_MAX;
        maxima[2] = -FLT_MAX;
        minima[0] = FLT_MAX;
        minima[1] = FLT_MAX;
        minima[2] = FLT_MAX;
    }
};

// Packed defaults store a float in the low word and clear the high word.
constexpr u64 kScale12 = 0x41400000;
constexpr u64 kDuration02 = 0x3e4ccccd;

struct WeaponLimits
{
    bool active;
    u8 reserved[79];
    u32 count;
    Limits limits[2];
    float scale;
    u64 scaleY;
    float interval;
    u64 duration;
    u64 state[2];
    u64 defaultScale;
    u64 history[29];
    u32 cursor;
};
#pragma pack(pop)
static_assert(sizeof(WeaponLimits) == 0x1A0, "Weapon limits size");

template<size_t... I>
static FORCEINLINE void ClearHistory(volatile WeaponLimits* state, std::index_sequence<I...>)
{
    int writes[] = { (state->history[I] = 0, 0)... };
    (void)writes;
}
}

// @decomp va=0x140fcba60 symbol=WeaponLimits_Init_140FCBA60 status=cleaned name=sub_140fcba60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE WeaponLimits* WeaponLimits_Init_140FCBA60(WeaponLimits* self)
{
    volatile WeaponLimits* state = self;
    state->count = 0;
    state->limits[0].Clear();
    state->limits[1].Clear();
    state->state[0] = 0;
    state->state[1] = 0;
    state->scale = 12.0f;
    state->scaleY = kScale12;
    state->interval = 0.1f;
    state->duration = kDuration02;
    state->defaultScale = kScale12;
    ClearHistory(state, std::make_index_sequence<29>{});
    state->cursor = 0;
    state->active = false;
    return self;
}
