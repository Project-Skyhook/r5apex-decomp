// @decomp-flags /fp:precise
#include <xmmintrin.h>
#include "tier0/platform.h"

namespace
{
struct FloatColor
{
    float r, g, b, a;
};
struct Image
{
    byte reserved0[8];
    byte* pixels;
    byte reserved1[0xc];
    int width, height, depth;
    int reserved2;
    float gamma;
    FloatColor contrast;
    FloatColor midpoint;
};

extern "C" float Pow_1411C57C0(float, float);
extern "C" __declspec(noalias) void SampleColor_1401C68E0(const Image*, Image*, int, int, int, const void*, FloatColor*);
extern "C" __declspec(noalias) void SampleColor_1401C7400(const Image*, Image*, int, int, int, const void*, FloatColor*);

static FORCEINLINE int ClampByte(int value)
{
    return value < 0 ? 0 : (value > 255 ? 255 : value);
}
static FORCEINLINE float Positive(float value)
{
    return value > 0.0f ? value : 0.0f;
}
static FORCEINLINE float Adjust(float value, float contrast, float midpoint)
{
    return (value - midpoint) * contrast + midpoint;
}
static FORCEINLINE int ConvertColor(float value, const Image* image, float gamma, float FloatColor::*channel)
{
    const float adjusted = Adjust(Positive(value), image->contrast.*channel, image->midpoint.*channel);
    return ClampByte(static_cast<int>(Pow_1411C57C0(adjusted / 255.0f, gamma) * 255.0f + 0.5f));
}
template <typename Sampler>
FORCEINLINE void ResampleVolume(const Image* source, Image* destination, int stepX, int stepY, int stepZ, const void* filter, Sampler sample)
{
    int sampleZ = (stepZ >> 1) - ((source->width * stepZ) >> 1);
    const float gamma = 1.0f / destination->gamma;
    const int originY = (stepY >> 1) - ((source->width * stepY) >> 1);
    const int originX = (stepX >> 1) - ((source->width * stepX) >> 1);
    for (int z = 0; z < destination->depth; ++z, sampleZ += stepZ)
    {
        int y = 0;
        if (y < destination->height)
        {
            int sampleY = originY;
            do
            {
                int x = 0;
                if (x < destination->width)
                {
                    int sampleX = originX;
                    ptrdiff_t offset = ((z * destination->height + y) * destination->width) * 4;
                    do
                    {
                        FloatColor value;
                        sample(source, destination, sampleX, sampleY, sampleZ, filter, &value);
                        (destination->pixels + offset)[0] = static_cast<byte>(ConvertColor(value.r, destination, gamma, &FloatColor::r));
                        (destination->pixels + offset)[1] = static_cast<byte>(ConvertColor(value.g, destination, gamma, &FloatColor::g));
                        (destination->pixels + offset)[2] = static_cast<byte>(ConvertColor(value.b, destination, gamma, &FloatColor::b));
                        const float alpha = Adjust(value.a, destination->contrast.a, destination->midpoint.a);
                        (destination->pixels + offset)[3] = static_cast<byte>(ClampByte(static_cast<int>(alpha + 0.5f)));
                        ++x;
                        sampleX += stepX;
                        offset += 4;
                    } while (x < destination->width);
                }
                ++y;
                sampleY += stepY;
            } while (y < destination->height);
        }
    }
}
}

// @decomp va=0x1401c4f50 symbol=ResampleGammaAdjustedRgbaVolume_1401C4F50 status=cleaned name=sub_1401c4f50 subsys=engine_core
extern "C" DECOMP_NOINLINE void ResampleGammaAdjustedRgbaVolume_1401C4F50(const Image* source, Image* destination, int stepX, int stepY, int stepZ, const void* filter)
{
    ResampleVolume(source, destination, stepX, stepY, stepZ, filter, SampleColor_1401C68E0);
}

// @decomp va=0x1401c5b30 symbol=ResampleGammaAdjustedRgbaVolume_1401C5B30 status=cleaned name=sub_1401c5b30 subsys=engine_core
extern "C" DECOMP_NOINLINE void ResampleGammaAdjustedRgbaVolume_1401C5B30(const Image* source, Image* destination, int stepX, int stepY, int stepZ, const void* filter)
{
    ResampleVolume(source, destination, stepX, stepY, stepZ, filter, SampleColor_1401C7400);
}
