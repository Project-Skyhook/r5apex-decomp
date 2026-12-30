// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/fast_sincos.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct ShakeGlobals
{
    byte pad[8];
    int frame;
    byte pad1[0x40 - 12];
    int tick;
};

extern "C" ShakeGlobals* g_Globals_14171F448;

extern "C" int g_FallTick_14D413E44;

FORCEINLINE float CosineEase(float fraction)
{
    return (1.0f - _mm_cvtss_f32(MathLib::FastSinCos(fraction * 3.1415927410125732f))) * 0.5f;
}
}

namespace
{
struct Entry
{
    void* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_EntityList_141F33F58[];
struct Player
{
    byte pad[0x98];
    int flags;
    byte pad1[0x118 - 0x9c];
    u32 parent;
    byte pad2[0x3dc - 0x11c];
    u32 vehicle;
    byte pad3[0x1a68 - 0x3e0];
    float speed;
    byte pad4[0x2cac - 0x1a6c];
    u32 state;
};

static FORCEINLINE void* Resolve(const u32& handle)
{
    if (static_cast<int>(handle) == -1)
        return nullptr;
    const auto& entry = g_EntityList_141F33F58[handle & 0xffff];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x14067e9c0 linkage=internal symbol=SpeedFactor_14067E9C0 status=cleaned name=SpeedFactor subsys=client_entities
static DECOMP_NOINLINE float SpeedFactor_14067E9C0(Player* player)
{
    if (Resolve(player->vehicle))
        return 0.f;
    if (player->flags & 0x200)
        return 0.f;
    if (Resolve(player->parent))
        return 0.f;
    float speed = float(fabs(double(player->speed)));
    float t = (speed - 250.f) / 1750.f;
    return 0.f + (t < 0.f ? 0.f : 1.f < t ? 1.f : t);
}

// @decomp va=0x14067ea70 symbol=Player_FallShake status=cleaned name=Player_FallShake subsys=client_entities
extern "C" DECOMP_NOINLINE void Player_FallShake(Player *self, void*, float *angles)
{
    double base = static_cast<unsigned char>(self->state >> 12) & 1 ? 0.3f : 0.0;
    float fall = SpeedFactor_14067E9C0(self);
    float amount = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(float(base)), _mm_set_ss(fall)));
    if (amount < 1.1920928955078125e-7f || g_FallTick_14D413E44 == g_Globals_14171F448->tick)
        return;
    g_FallTick_14D413E44 = g_Globals_14171F448->tick;
    float scale = CosineEase(amount);
    if (!(g_Globals_14171F448->frame & 1))
        scale = -scale;
    angles[0] += scale * 0.0f;
    u64 anglesLateBits;
    _addcarry_u64(0, reinterpret_cast<u64>(angles), 0, &anglesLateBits);
    angles = reinterpret_cast<float *>(anglesLateBits);
    angles[1] += scale * 0.2f;
    angles = reinterpret_cast<float *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(angles))));
    angles[2] += scale * 0.4f;
}
