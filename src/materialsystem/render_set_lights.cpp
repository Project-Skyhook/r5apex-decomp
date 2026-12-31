#include <intrin.h>
#include "mathlib/vector.h"
#include <float.h>
#include <emmintrin.h>

namespace
{
constexpr float kDefaultAttenuation = 1.0f + 4.0f * FLT_EPSILON;

struct Light
{
    struct { u32 x, y, z; } position;
    float radiusSquared;
    Vector color;
    float pad;
    float attenuation[2];
};

struct LightState
{
    u64 header;
    u32 reserved;
    u32 type;
    struct { u32 x, y, z; } position;
    float invRadius;
    float invRadiusSquared;
    float attenuation[2];
    float cone;
    u32 pad30;
    float offset[2];
    float scale;
    byte pad40[12];
    float bias;
    byte pad50[12];
    u32 flags;
    Vector color;
    u32 channel;
    Vector4D parameters;
};
static_assert(sizeof(Light) == 40, "Input light stride");
static_assert(offsetof(LightState, flags) == 0x5c, "Light flags");
static_assert(offsetof(LightState, parameters) == 0x70, "Light parameters");
static_assert(sizeof(LightState) == 128, "Light state stride");

extern "C" LightState g_Lights_141AB6B80[];
extern "C" unsigned g_LightCount_141CFAB80;
extern "C" int g_LightIndex_141CFAB84;
extern "C" float Sqrt_141203A58(float);
extern "C" void Render_UploadLights_140410600();
}

// @decomp va=0x1403d44f0 symbol=Render_SetLights_1403D44F0 status=cleaned name=Render_SetLights subsys=rendering
extern "C" DECOMP_NOINLINE void Render_SetLights_1403D44F0(void*, unsigned count, const Light* lights)
{
    for (unsigned i = 0; i < count; ++i)
    {
        auto& dst = g_Lights_141AB6B80[i];
        const auto& src = lights[i];
        const float radius = Sqrt_141203A58(src.radiusSquared + FLT_MIN);
        dst.color = src.color;
        dst.flags |= 1;
        const float inverse = 1.0f / radius;
        dst.position.x = src.position.x;
        dst.position.y = src.position.y;
        const u32 z = src.position.z;
        dst.attenuation[0] = kDefaultAttenuation;
        dst.attenuation[1] = -2.0f * kDefaultAttenuation;
        dst.position.z = z;
        dst.header = 0;
        dst.cone = 1.0f;
        dst.pad30 = 0;
        dst.type = 0;
        dst.channel = 0;
        dst.offset[0] = dst.offset[1] = 0.0f;
        dst.scale = 1.0f;
        dst.bias = 0.0f;
        dst.invRadius = inverse;
        _ReadBarrier();
        dst.invRadiusSquared = inverse * inverse;
        dst.attenuation[0] = src.attenuation[0];
        dst.attenuation[1] = src.attenuation[1];
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&dst.parameters), _mm_setzero_si128());
    }
    g_LightCount_141CFAB80 = g_LightCount_141CFAB80 <= count ? count : g_LightCount_141CFAB80;
    Render_UploadLights_140410600();
    g_LightIndex_141CFAB84 = (g_LightIndex_141CFAB84 + 1) % 2;
}
