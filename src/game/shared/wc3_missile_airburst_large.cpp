// Source Engine game/shared: MissileAirBurst implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };

struct alignas(16) EffectData
{
    Vector origin;
    float pad;
    __m128 start;
    float flags;
    Vector direction;
    int material;
    u32 handle;
    int index;
    float scale;
    u64 value;
    u64 color;
    byte attachment;
    int params[2];
    int count;
    u64 extra;
    int effect;
    byte enabled;
    int source;
    byte reserved[12];
    byte custom;
};
extern "C" void DispatchTempEffect_140E1EEB0(const char*, const EffectData*, u64);
}

// @decomp va=0x141017b90 symbol=MissileAirBurst_141017B90 status=cleaned name=MissileAirBurst subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileAirBurst_141017B90(const byte* entity, const Vector& origin, const Vector& direction, int effect, u64 mask)
{
    EffectData data;
    data.scale = 1.f;
    data.start = _mm_setzero_ps();
    data.origin.x = origin.x;
    data.origin.y = origin.y;
    data.origin.z = origin.z;
    data.direction.x = direction.x;
    data.direction.y = direction.y;
    data.direction.z = direction.z;
    data.pad = 0.f;
    data.flags = 0.f;
    data.material = 0;
    data.index = -1;
    data.color = 0;
    data.attachment = 0;
    data.value = 0;
    data.params[0] = data.params[1] = 0;
    data.extra = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.source = -1;
    data.effect = effect;
    data.handle = entity ? *reinterpret_cast<const u32*>(entity + 8) : ~0u;
    DispatchTempEffect_140E1EEB0("MissileAirBurst", &data, mask);
}
