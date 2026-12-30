#include "tier0/platform.h"
#include <malloc.h>
#include <string.h>

namespace
{
struct ImageFormatInfo
{
    const char* name;
    u8 bytesPerPixel;
    byte reserved[6];
    u8 flags;
};

extern "C" ImageFormatInfo g_ImageFormats_141716900[];
}

// @decomp va=0x1401b8bd0 symbol=Image_FlipRows status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Image_FlipRows(byte* input, byte* output, int width, int height, int format)
{
    ptrdiff_t index = ptrdiff_t(format) + 1;
    const auto& info = g_ImageFormats_141716900[index];
    if (g_ImageFormats_141716900[index].flags & 1)
        return false;
    const int stride = info.bytesPerPixel * width;
    byte* last = output + (height - 1) * stride;
    if (input == output)
    {
        auto* row = static_cast<byte*>(_alloca((stride + 15) & ~ptrdiff_t(15)));
        for (int i = 0; i < (height >> 1); ++i)
        {
            memcpy(row, input, stride);
            memcpy(input, last, stride);
            memcpy(last, row, stride);
            input += stride;
            last -= stride;
        }
    }
    else
    {
        for (int i = 0; i < height; ++i)
        {
            memcpy(last, input, stride);
            input += stride;
            last -= stride;
        }
    }
    return true;
}
