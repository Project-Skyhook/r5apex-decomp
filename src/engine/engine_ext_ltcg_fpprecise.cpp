// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine engine: MeasureNormalizedPixelRange implementation.
#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

extern "C" __declspec(selectany) int _fltused = 0x9875;

extern "C" float g_normalizedBytes_1660AB330[256];

static DECOMP_NOINLINE void BuildNormalizedByteTable_1401B8200()
{
    float value = -127.0f;
    for (u32 i = 0; i < 128; ++i)
    {
        const float normalized = value / 127.0f;
        g_normalizedBytes_1660AB330[i] = normalized;
        g_normalizedBytes_1660AB330[255 - i] = -normalized;
        value += 1.0f;
    }
}

namespace
{
struct PixelRange
{
    float scale, minimumX, minimumY, maximumX, maximumY;
};
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
}

// @decomp va=0x1401b86e0 symbol=MeasureNormalizedPixelRange_1401B86E0 status=cleaned name=MeasureNormalizedPixelRange subsys=engine_core
extern "C" DECOMP_NOINLINE void MeasureNormalizedPixelRange_1401B86E0(const byte* pixels, u32 width, u32 height, PixelRange* range)
{
    if (g_normalizedBytes_1660AB330[0] != -1.0f)
        BuildNormalizedByteTable_1401B8200();
    float minimumX = range->minimumX;
    u32 i = 0;
    float minimumY = range->minimumY;
    float maximumX = range->maximumX;
    float maximumY = range->maximumY;
    const u32 size = width * height * 4;
    if (size)
    {
        do
        {
            const float x = g_normalizedBytes_1660AB330[pixels[i]];
            const float y = g_normalizedBytes_1660AB330[pixels[i + 1]];
            const float z = g_normalizedBytes_1660AB330[pixels[i + 2]];
            const float magnitude = Max(float(fabs(double(x))), float(fabs(double(y))));
            const float divisor = Max(range->scale * magnitude, z);
            const float scaledX = x / divisor;
            const float scaledY = y / divisor;
            minimumX = Min(minimumX, scaledX);
            minimumY = Min(minimumY, scaledY);
            maximumX = Max(maximumX, scaledX);
            maximumY = Max(maximumY, scaledY);
            i += 4;
        } while (i < size);
    }
    range->minimumX = minimumX;
    range->minimumY = minimumY;
    range->maximumX = maximumX;
    range->maximumY = maximumY;
}

