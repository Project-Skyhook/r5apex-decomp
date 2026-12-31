#include "materialsystem/image_format.h"
#include "tier0/index_bits.h"

using namespace ImageFormat;

// @decomp-flags /fp:precise

// @decomp va=0x1401bfcd0 symbol=MemoryRequired_1401BFCD0 status=cleaned name=Image_GetMemRequired subsys=engine_core
extern "C" DECOMP_NOINLINE s32 MemoryRequired_1401BFCD0(s32 width, s32 height, s32 depthInput, s32 numMipMaps, s32 format, s32* outHeight)
{
    s32 depth = IndexOps::ThroughCarry(depthInput);
    if (depth < 1)
        depth = 1;

    if (numMipMaps == 1)
    {
        const Descriptor& fmt = g_Formats_141716900[s64(format) + 1];
        if (fmt.flags & 1)
        {
            width = (width + 3) >> 2;
            height = (height + 3) >> 2;
        }
        u32 scaled;
        _subborrow_u32(0, static_cast<u32>(fmt.bytes) * width * height, 0, &scaled);
        const auto size = scaled * depth;
        if (outHeight)
        {
            *outHeight = height;
            if (fmt.flags & 1)
                *outHeight = height * 4;
        }
        return size;
    }

    u32 total = 0;
    if (outHeight)
        *outHeight = 0;
    while (true)
    {
        total += MemoryRequired_1401BFCD0(width, height, depth, 1, format, nullptr);
        if (width == 1 && height == 1 && depth == 1)
            break;
        width >>= 1;
        height >>= 1;
        depth >>= 1;
        if (width < 1) width = 1;
        if (height < 1) height = 1;
        if (depth < 1) depth = 1;
        if (numMipMaps != 0 && --numMipMaps == 0)
            break;
    }
    return total;
}
