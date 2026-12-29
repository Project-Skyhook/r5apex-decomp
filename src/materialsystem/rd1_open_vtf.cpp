// Source Engine materialsystem: TexOpenVtf implementation.
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Region
{
    int x, y, width, height;
};

struct Interface
{
    void** methods;
};

struct Texture
{
    u8 reserved00[0x14];
    u32 flags;
    u8 reserved18[0xc];
    int format;
    u16 width;
    u8 reserved2A[6];
    u16 actualWidth, actualHeight, actualDepth;
    u16 reserved36;
    u16 frameCount;
    u8 reserved3A[0x1e];
    Interface* regenerator;
};

extern "C" void ComputeTextureSize_1403D7080(Texture*, bool, void*);
extern "C" float MathFunction_1412009E0(float);
extern "C" Interface* CreateTexture_1405A0D00();
extern "C" int g_TextureFormats_141361DA0[];
extern "C" Interface* g_ErrorRegenerator_141986DC8;

FORCEINLINE bool NativeFormat(int format)
{
    switch (format)
    {
    case 22: case 23: case 24: case 25: case 26: case 27: case 29: case 31: case 68:
        return true;
    default:
        return false;
    }
}
}

// @decomp va=0x1403d99f0 symbol=TexOpenVtf_1403D99F0 status=cleaned name=TexOpenVtf subsys=rendering
extern "C" DECOMP_NOINLINE Interface* TexOpenVtf_1403D99F0(Texture* texture, const Region* source, Region* destination)
{
    ComputeTextureSize_1403D7080(texture, false, nullptr);
    const u32 actualWidth = texture->actualWidth;
    int ratio = 1;
    if (actualWidth)
        ratio = texture->width / actualWidth;
    int shift = 0;
    while (ratio > 1)
    {
        ratio >>= 1;
        ++shift;
    }
    if (shift)
    {
        const float scale = 1.0f / static_cast<float>(1 << shift);
        int left = static_cast<int>(static_cast<float>(source->x) * scale);
        destination->x = left;
        int top = static_cast<int>(static_cast<float>(source->y) * scale);
        destination->y = top;
        destination->width = static_cast<int>(MathFunction_1412009E0(static_cast<float>(source->x + source->width) * scale)) - left;
        destination->height = static_cast<int>(MathFunction_1412009E0(static_cast<float>(source->y + source->height) * scale)) - top;
    }
    else
        *destination = *source;

    auto* regenerator = texture->regenerator;
    Interface* image;
    if (regenerator && reinterpret_cast<bool (*)(Interface*)>(regenerator->methods[3])(regenerator))
    {
        regenerator = texture->regenerator;
        image = reinterpret_cast<Interface* (*)(Interface*)>(regenerator->methods[4])(regenerator);
    }
    else
        image = CreateTexture_1405A0D00();

    const int sourceFormat = texture->format;
    int format = g_TextureFormats_141361DA0[sourceFormat];
    if (format != sourceFormat && !NativeFormat(sourceFormat))
    {
        format = 0;
        if (!(texture->flags & 0x3000) && sourceFormat == 5)
            format = 5;
    }
    using Init = void (*)(Interface*, u32, u32, u32, int, u32, u32, int);
    reinterpret_cast<Init>(image->methods[2])(image, texture->actualWidth, texture->actualHeight, texture->actualDepth,
        format, texture->flags, texture->frameCount, -1);
    regenerator = texture->regenerator;
    if (regenerator)
        reinterpret_cast<void (*)(Interface*, Texture*, Interface*, Region*)>(regenerator->methods[1])(
            regenerator, texture, image, destination);
    else
    {
        regenerator = g_ErrorRegenerator_141986DC8;
        reinterpret_cast<void (*)(Interface*, Texture*, Interface*, Region*)>(regenerator->methods[1])(
            regenerator, texture, image, nullptr);
    }
    return image;
}
