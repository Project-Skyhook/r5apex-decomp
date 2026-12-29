// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <emmintrin.h>

// --- Merged from rd1_create_rasterizer.cpp ---
namespace src_u0 {
// Source Engine materialsystem: CreateRasterizerState implementation.

namespace
{
struct ConsoleValue
{
    u8 reserved[0x68];
    float number;
    int integer;
};
struct RasterizerDesc
{
    u32 fillMode;
    u32 cullMode;
    u32 counterClockwise;
    int depthBias;
    float depthBiasClamp;
    float slopeDepthBias;
    u32 depthClip;
    u32 scissor;
    u32 multisample;
    u32 antialiasedLine;
};
struct Device
{
    void** methods;
};

extern "C" Device* g_Device_14D3F7F08;
extern "C" ConsoleValue* g_DefaultDepthBias_141F040C8;
extern "C" ConsoleValue* g_DefaultSlopeBias_141F03BC8;
extern "C" ConsoleValue* g_DefaultBiasClamp_141F04348;
extern "C" ConsoleValue* g_Bias10_141F03EE8;
extern "C" ConsoleValue* g_Slope10_141F042A8;
extern "C" ConsoleValue* g_Clamp10_141F03948;
extern "C" ConsoleValue* g_Bias20_141F03DA8;
extern "C" ConsoleValue* g_Bias40_141F03F88;
extern "C" ConsoleValue* g_Slope2040_141F04208;
extern "C" ConsoleValue* g_Clamp2040_141F03B28;
extern "C" ConsoleValue* g_Bias50_141F03A88;
extern "C" ConsoleValue* g_Slope50_141F03E48;
extern "C" ConsoleValue* g_Clamp50_141F03D08;
extern "C" ConsoleValue* g_BiasFallback_141F04028;
extern "C" ConsoleValue* g_SlopeFallback_141F04168;
extern "C" ConsoleValue* g_ClampFallback_141F03C68;
}

// @decomp va=0x14041a5f0 symbol=CreateRasterizerState_14041A5F0 status=cleaned name=CreateRasterizerState subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateRasterizerState_14041A5F0(u16 flags)
{
    RasterizerDesc desc;
    desc.fillMode = 3 - (flags & 1);
    desc.cullMode = (flags >> 1) & 3;
    desc.counterClockwise = (flags >> 3) & 1;
    switch (flags & 0x70)
    {
    case 0:
        desc.depthBias = static_cast<int>(static_cast<float>(g_DefaultDepthBias_141F040C8->integer) * -1.0f);
        desc.slopeDepthBias = g_DefaultSlopeBias_141F03BC8->number * -1.0f;
        desc.depthBiasClamp = g_DefaultBiasClamp_141F04348->number * -1.0f;
        break;
    case 0x10:
        desc.depthBias = static_cast<int>(static_cast<float>(g_Bias10_141F03EE8->integer) * -1.0f);
        desc.slopeDepthBias = g_Slope10_141F042A8->number * -1.0f;
        desc.depthBiasClamp = g_Clamp10_141F03948->number * -1.0f;
        break;
    case 0x20:
        desc.depthBias = g_Bias20_141F03DA8->integer;
        desc.slopeDepthBias = g_Slope2040_141F04208->number;
        desc.depthBiasClamp = g_Clamp2040_141F03B28->number;
        break;
    case 0x40:
        desc.depthBias = g_Bias40_141F03F88->integer;
        desc.slopeDepthBias = g_Slope2040_141F04208->number;
        desc.depthBiasClamp = g_Clamp2040_141F03B28->number;
        break;
    case 0x50:
        desc.depthBias = static_cast<int>(static_cast<float>(g_Bias50_141F03A88->integer) * -1.0f);
        desc.slopeDepthBias = g_Slope50_141F03E48->number * -1.0f;
        desc.depthBiasClamp = g_Clamp50_141F03D08->number * -1.0f;
        break;
    default:
        desc.depthBias = static_cast<int>(static_cast<float>(g_BiasFallback_141F04028->integer) * -1.0f);
        desc.slopeDepthBias = g_SlopeFallback_141F04168->number * -1.0f;
        desc.depthBiasClamp = g_ClampFallback_141F03C68->number * -1.0f;
        break;
    }
    desc.depthClip = 1;
    desc.scissor = (flags >> 7) & 1;
    desc.multisample = 1;
    desc.antialiasedLine = 1;

    void* output;
    auto* device = g_Device_14D3F7F08;
    using CreateState = int (*)(Device*, const RasterizerDesc*, void**);
    reinterpret_cast<CreateState>(device->methods[0xb0 / 8])(device, &desc, &output);
    return output;
}
} // namespace src_u0

// --- Merged from rd1_frame_time.cpp ---
namespace src_u1 {
// Source Engine materialsystem: GetScaledFrameTime implementation.

// @decomp va=0x1403c3dd0 symbol=GetScaledFrameTime_1403C3DD0 status=cleaned name=GetScaledFrameTime subsys=rendering
extern "C" DECOMP_NOINLINE double GetScaledFrameTime_1403C3DD0(const double* samples,
    const double* previous, unsigned index, unsigned previousIndex, float duration, float scale, float offset)
{
    double current = samples[index];
    const double baseline = previous && previous != samples ? previous[index] : samples[previousIndex];
    if (!previous)
        current += baseline;
    const double ratio = (current - baseline) / duration;
    double fraction = 0.0;
    if (ratio >= fraction)
        fraction = _mm_cvtsd_f64(_mm_min_sd(_mm_set_sd(1.0), _mm_set_sd(ratio)));
    return offset + scale * fraction;
}
} // namespace src_u1

// --- Merged from rd2_clip_plane.cpp ---
namespace src_u2 {
// Source Engine materialsystem: ClipPlane implementation.

namespace RenderBounds
{
struct Vector
{
    float x, y, z;

    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
extern "C" Vector g_InvalidPosition_141F06DE0;

static FORCEINLINE float Dot(const Vector& a, const Vector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static FORCEINLINE void Intersect(Vector& destination, const Vector& source, float a, float b)
{
    float inverse = 1.0f / (a - b);
    Vector result;
    result.x = source.x + (destination.x - source.x) * a * inverse;
    result.y = source.y + (destination.y - source.y) * a * inverse;
    result.z = source.z + (destination.z - source.z) * a * inverse;
    destination = result;
}

// @decomp va=0x140430300 symbol=ClipPlane_140430300 status=cleaned name=ClipPlane subsys=rendering
extern "C" DECOMP_NOINLINE bool ClipPlane_140430300(
    const Vector& normal, const Vector& origin, Vector& start, Vector& end, float tolerance)
{
    const Vector fromStart{start.x - origin.x, start.y - origin.y, start.z - origin.z};
    float a = Dot(normal, fromStart) + tolerance;
    const Vector fromEnd{end.x - origin.x, end.y - origin.y, end.z - origin.z};
    float b = Dot(normal, fromEnd) + tolerance;
    if (a >= 0)
    {
        if (!(b >= 0))
            Intersect(end, start, a, b);
    }
    else if (b >= 0)
        Intersect(start, end, b, a);
    else
    {
        start = g_InvalidPosition_141F06DE0;
        end = g_InvalidPosition_141F06DE0;
        return false;
    }
    return true;
}
}
} // namespace src_u2
