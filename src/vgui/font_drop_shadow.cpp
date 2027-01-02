#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/platform.h"
#include <malloc.h>
#include <cassert>
#include <climits>

namespace
{
struct Pixel
{
    byte red;
    byte green;
    byte blue;
    byte alpha;
};
}
extern "C" void* MoveMemory_14119E100(void*, const void*, size_t);

// @decomp va=0x1405317a0 symbol=ApplyDropShadowToTexture_1405317A0 status=cleaned name=ApplyDropShadowToTexture subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ApplyDropShadowToTexture_1405317A0(int widthInput, int height, Pixel* pixels, int shift)
{
    const int width = widthInput;
    assert(shift >= 0 && width >= 0 && height >= 0 && s64(width) * height <= INT_MAX / 4);
    if (!shift)
        return;
    const size_t bytes = IndexOps::ThroughCarry(width) * height * 4;
    auto* const original = static_cast<Pixel*>(_alloca((bytes + 15) & ~size_t(15)));
    MoveMemory_14119E100(original, pixels, bytes);

    for (int y = height - 1; y >= shift; --y)
    {
        for (int x = width - 1; x >= shift; --x)
        {
            auto& shadow = *reinterpret_cast<Pixel*>(reinterpret_cast<byte*>(pixels) + (y * width + x) * 4);
            shadow.red = 0;
            shadow.green = 0;
            shadow.blue = 0;
            const auto& oldPixel = *reinterpret_cast<const Pixel*>(reinterpret_cast<const byte*>(original) + (x - shift + (y - shift) * width) * 4);
            shadow.alpha = oldPixel.alpha;
        }
    }

    for (int y = 0; y < height; ++y)
    {
        const Pixel* row = reinterpret_cast<const Pixel*>(reinterpret_cast<const byte*>(original) + y * width * 4);
        for (int x = 0; x < width; ++x)
        {
            const Pixel& source = *row++;
            pixels->red = static_cast<byte>(static_cast<unsigned>(source.red) * source.alpha / 255);
            pixels->green = static_cast<byte>(static_cast<unsigned>(source.green) * source.alpha / 255);
            pixels->blue = static_cast<byte>(static_cast<unsigned>(source.blue) * source.alpha / 255);
            pixels->alpha = pixels->alpha > source.alpha ? pixels->alpha : source.alpha;
            ++pixels;
        }
    }
}
