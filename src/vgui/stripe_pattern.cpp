#include "tier0/platform.h"

// @decomp va=0x140534be0 symbol=FillGrayStripes status=cleaned
extern "C" DECOMP_NOINLINE void FillGrayStripes(int width, int height, u32* pixels)
{
    for (int i = 0; i < width * height; ++i)
    {
        u32 gray = (i & 3) * 256 / 8;
        pixels[i] = (((((gray << 8) | gray) << 8) | gray) << 8) | 0xff;
    }
}
