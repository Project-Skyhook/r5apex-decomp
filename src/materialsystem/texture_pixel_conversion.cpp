#include "tier0/memalloc.h"

namespace
{
extern "C" bool g_UseSmallBuffer_141718B1B;
extern "C" byte g_PixelBuffer_1671FE500[64];

// The upload path supplies at least one pixel.
template<int Channels>
static FORCEINLINE byte* ConvertPixels(byte* source, size_t count)
{
    const u32 size = static_cast<u32>(count) * 4;
    byte* buffer;
    if (size <= sizeof(g_PixelBuffer_1671FE500) && g_UseSmallBuffer_141718B1B)
        buffer = g_PixelBuffer_1671FE500;
    else
        buffer = static_cast<byte*>(MemAlloc_Get()->AllocImpl(size));

    byte* dest = buffer;
    do
    {
        dest[0] = source[2];
        dest[1] = source[1];
        dest[2] = source[0];
        dest[3] = Channels == 4 ? source[3] : 255;
        dest += 4;
        source += Channels;
    } while (--count);
    return buffer;
}
}

// @decomp va=0x140411950 symbol=Render_ConvertPixels_140411950 status=cleaned name=Render_ConvertPixels subsys=rendering
extern "C" DECOMP_NOINLINE byte* Render_ConvertPixels_140411950(int target, u32 width, u32 height, int format, byte* source)
{
    if (format == 3 && (target & ~32) == 0)
        return ConvertPixels<3>(source, width * height);
    if (format == 12 && target == 0)
        return ConvertPixels<4>(source, width * height);
    return source;
}
