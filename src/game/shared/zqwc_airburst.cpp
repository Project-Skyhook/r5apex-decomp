// Shared weapons: evaluates missile airburst trigger conditions.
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
    int reserved0;
    u64 secondary;
    int secondaryIndex;
    int reserved1;
    u64 secondaryFlags;
    u32 handle;
    int index;
    float scale;
    int value[2];
    int color[2];
    byte attachment;
    int params[2];
    int count;
    int extra[2];
    int effect;
    byte enabled;
    int source;
    byte reserved[12];
    byte custom;
    byte tail[12];
};
extern "C" void DispatchTempEffect_1406D1C20(const char*, const EffectData*);
}

// @decomp va=0x140a54770 symbol=MissileAirBurst_140A54770 status=cleaned name=MissileAirBurst subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileAirBurst_140A54770(const byte* entity, const Vector& origin, const Vector& direction, int effect, u64)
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
    data.secondary = 0;
    data.secondaryIndex = 0;
    data.secondaryFlags = 0;
    data.index = -1;
    data.color[0] = data.color[1] = 0;
    data.attachment = 0;
    data.value[0] = data.value[1] = 0;
    data.params[0] = data.params[1] = 0;
    data.extra[0] = data.extra[1] = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.source = -1;
    data.effect = effect;
    data.handle = entity ? *reinterpret_cast<const u32*>(entity + 8) : ~0u;
    DispatchTempEffect_1406D1C20("MissileAirBurst", &data);
}
