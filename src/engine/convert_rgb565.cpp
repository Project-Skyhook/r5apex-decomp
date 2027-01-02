#include "tier0/platform.h"
#include <cassert>

// @decomp va=0x1401b9f50 symbol=ImageLoader_RGB565ToRGBA8888 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGB565ToRGBA8888(const u16* src, u8* dst, s32 pixels)
{
    assert(pixels >= 0);
    assert(src && dst);
    const size_t bytes = size_t(pixels) * sizeof(u16);
    const u16* end = src + pixels;
    const size_t count = src <= end ? bytes / sizeof(u16) : 0;
    for (size_t i = 0; i < count; ++i, ++src, dst += 4)
    {
        u16 pixel = *src;
        u32 b = pixel & 31;
        u32 g = (pixel >> 5) & 63;
        int r = pixel >> 11;
        dst[0] = u8((r << 3) | (r >> 2));
        dst[1] = u8((g << 2) | (g >> 4));
        dst[2] = u8((b << 3) | (b >> 2));
        dst[3] = 255;
    }
}
