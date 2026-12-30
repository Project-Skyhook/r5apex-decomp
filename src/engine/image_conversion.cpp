#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x1401b8f50 symbol=ImageLoader_RGBA8888ToRGBA32323232F status=cleaned name=ImageLoader::RGBA8888ToRGBA32323232F subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGBA32323232F(const u8* src, float* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[0] * (1.0f / 255.0f);
        dst[1] = src[1] * (1.0f / 255.0f);
        dst[2] = src[2] * (1.0f / 255.0f);
        dst[3] = src[3] * (1.0f / 255.0f);
    }
}

// @decomp va=0x1401b8ff0 symbol=ImageLoader_RGBA8888ToRGB323232F status=cleaned name=ImageLoader::RGBA8888ToRGB323232F subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGB323232F(const u8* src, float* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 3)
    {
        dst[0] = src[0] * (1.0f / 255.0f);
        dst[1] = src[1] * (1.0f / 255.0f);
        dst[2] = src[2] * (1.0f / 255.0f);
    }
}

// @decomp va=0x1401b9190 symbol=ImageLoader_RGBA8888ToRG3232F status=cleaned name=ImageLoader::RGBA8888ToRG3232F subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRG3232F(const u8* src, float* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 2)
    {
        dst[0] = src[0] * (1.0f / 255.0f);
        dst[1] = src[1] * (1.0f / 255.0f);
    }
}

// @decomp va=0x1401b92c0 symbol=ImageLoader_RGBA8888ToR32F status=cleaned name=ImageLoader::RGBA8888ToR32F subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToR32F(const u8* src, float* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, ++dst)
    {
        dst[0] = src[0] * (1.0f / 255.0f);
    }
}

// @decomp va=0x1401b9380 symbol=ImageLoader_CopyRGBA8888 status=cleaned name=ImageLoader::CopyRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_CopyRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    memmove(dst, src, pixels * 4);
}

// @decomp va=0x1401b93a0 symbol=ImageLoader_RGBA8888ToABGR8888 status=cleaned name=ImageLoader::RGBA8888ToABGR8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToABGR8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[3];
        dst[1] = src[2];
        dst[2] = src[1];
        dst[3] = src[0];
    }
}

// @decomp va=0x1401b9400 symbol=ImageLoader_RGBA8888ToRGB888 status=cleaned name=ImageLoader::RGBA8888ToRGB888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGB888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 3)
    {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
}

// @decomp va=0x1401b9450 symbol=ImageLoader_RGBA8888ToBGR888 status=cleaned name=ImageLoader::RGBA8888ToBGR888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToBGR888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 3)
    {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
    }
}

// @decomp va=0x1401b94a0 symbol=ImageLoader_RGBA8888ToR8 status=cleaned name=ImageLoader::RGBA8888ToR8 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToR8(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, ++dst)
    {
        dst[0] = src[0];
    }
}

// @decomp va=0x1401b94e0 symbol=ImageLoader_RGBA8888ToRG88 status=cleaned name=ImageLoader::RGBA8888ToRG88 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRG88(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 2)
    {
        dst[0] = src[0];
        dst[1] = src[1];
    }
}

// @decomp va=0x1401b9510 symbol=ImageLoader_RGBA8888ToI8 status=cleaned name=ImageLoader::RGBA8888ToI8 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToI8(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, ++dst)
    {
        dst[0] = static_cast<u8>(src[0] * 0.299f + src[1] * 0.587f + src[2] * 0.114f);
    }
}

// @decomp va=0x1401b96b0 symbol=ImageLoader_RGBA8888ToIA88 status=cleaned name=ImageLoader::RGBA8888ToIA88 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToIA88(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 2)
    {
        dst[0] = static_cast<u8>(src[0] * 0.299f + src[1] * 0.587f + src[2] * 0.114f);
        dst[1] = src[3];
    }
}

// @decomp va=0x1401b9880 symbol=ImageLoader_RGBA8888ToA8 status=cleaned name=ImageLoader::RGBA8888ToA8 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToA8(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, ++dst)
    {
        dst[0] = src[3];
    }
}

// @decomp va=0x1401b98c0 symbol=ImageLoader_RGBA8888ToRGB888BlueScreen status=cleaned name=ImageLoader::RGBA8888ToRGB888BlueScreen subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGB888BlueScreen(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 3)
    {
        if (src[3] == 0)
        {
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 255;
        }
        else
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
        }
    }
}

// @decomp va=0x1401b9920 symbol=ImageLoader_RGBA8888ToBGR888BlueScreen status=cleaned name=ImageLoader::RGBA8888ToBGR888BlueScreen subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToBGR888BlueScreen(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 3)
    {
        if (src[3] == 0)
        {
            dst[2] = 0;
            dst[1] = 0;
            dst[0] = 255;
        }
        else
        {
            dst[2] = src[0];
            dst[1] = src[1];
            dst[0] = src[2];
        }
    }
}

// @decomp va=0x1401b9980 symbol=ImageLoader_RGBA8888ToARGB8888 status=cleaned name=ImageLoader::RGBA8888ToARGB8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToARGB8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[3];
        dst[1] = src[0];
        dst[2] = src[1];
        dst[3] = src[2];
    }
}

// @decomp va=0x1401b99e0 symbol=ImageLoader_RGBA8888ToBGRA8888 status=cleaned name=ImageLoader::RGBA8888ToBGRA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToBGRA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
        dst[3] = src[3];
    }
}

// @decomp va=0x1401b9a40 symbol=ImageLoader_RGBA8888ToBGRX8888 status=cleaned name=ImageLoader::RGBA8888ToBGRX8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToBGRX8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
    }
}

// @decomp va=0x1401b9c00 symbol=ImageLoader_RGBA8888ToARGB4444 status=cleaned name=ImageLoader::RGBA8888ToARGB4444 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToARGB4444(const u8* src, u16* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, ++dst)
    {
        u16 value = static_cast<u16>(((src[0] & 0xfff0) << 4) | src[1]);
        value = static_cast<u16>((value & 0xfff0) | ((src[3] & 0xfff0) << 8));
        *dst = static_cast<u16>(value | (src[2] >> 4));
    }
}

// @decomp va=0x1401b9c70 symbol=ImageLoader_RGB888ToRGBA8888 status=cleaned name=ImageLoader::RGB888ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGB888ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 3;
    for (; src < end; src += 3, dst += 4)
    {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = 255;
    }
}

// @decomp va=0x1401b9cc0 symbol=ImageLoader_BGR888ToRGBA8888 status=cleaned name=ImageLoader::BGR888ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_BGR888ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 3;
    for (; src < end; src += 3, dst += 4)
    {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
        dst[3] = 255;
    }
}

// @decomp va=0x1401b9d10 symbol=ImageLoader_I8ToRGBA8888 status=cleaned name=ImageLoader::I8ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_I8ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels;
    for (; src < end; ++src, dst += 4)
    {
        dst[0] = src[0];
        dst[1] = src[0];
        dst[2] = src[0];
        dst[3] = 255;
    }
}

// @decomp va=0x1401b9d50 symbol=ImageLoader_IA88ToRGBA8888 status=cleaned name=ImageLoader::IA88ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_IA88ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 2;
    for (; src < end; src += 2, dst += 4)
    {
        dst[0] = src[0];
        dst[1] = src[0];
        dst[2] = src[0];
        dst[3] = src[1];
    }
}

// @decomp va=0x1401b9da0 symbol=ImageLoader_A8ToRGBA8888 status=cleaned name=ImageLoader::A8ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_A8ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels;
    for (; src < end; ++src, dst += 4)
    {
        dst[0] = src[0];
        dst[1] = src[0];
        dst[2] = src[0];
        dst[3] = src[0];
    }
}

// @decomp va=0x1401b9de0 symbol=ImageLoader_RGB888BlueScreenToRGBA8888 status=cleaned name=ImageLoader::RGB888BlueScreenToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGB888BlueScreenToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 3;
    for (; src < end; src += 3, dst += 4)
    {
        if (src[0] == 0 && src[1] == 0 && src[2] == 255)
        {
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0;
            dst[3] = 0;
        }
        else
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = 255;
        }
    }
}

// @decomp va=0x1401b9e40 symbol=ImageLoader_BGR888BlueScreenToRGBA8888 status=cleaned name=ImageLoader::BGR888BlueScreenToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_BGR888BlueScreenToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 3;
    for (; src < end; src += 3, dst += 4)
    {
        if (src[2] == 0 && src[1] == 0 && src[0] == 255)
        {
            dst[2] = 0;
            dst[1] = 0;
            dst[0] = 0;
            dst[3] = 0;
        }
        else
        {
            dst[2] = src[0];
            dst[1] = src[1];
            dst[0] = src[2];
            dst[3] = 255;
        }
    }
}

// @decomp va=0x1401b9ea0 symbol=ImageLoader_ARGB8888ToRGBA8888 status=cleaned name=ImageLoader::ARGB8888ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_ARGB8888ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[1];
        dst[1] = src[2];
        dst[2] = src[3];
        dst[3] = src[0];
    }
}

// @decomp va=0x1401b9f00 symbol=ImageLoader_BGRX8888ToRGBA8888 status=cleaned name=ImageLoader::BGRX8888ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_BGRX8888ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 4;
    for (; src < end; src += 4, dst += 4)
    {
        dst[0] = src[2];
        dst[1] = src[1];
        dst[2] = src[0];
        dst[3] = 255;
    }
}

// @decomp va=0x1401ba130 symbol=ImageLoader_ARGB4444ToRGBA8888 status=cleaned name=ImageLoader::ARGB4444ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_ARGB4444ToRGBA8888(const u16* src, u8* dst, s32 pixels)
{
    const size_t bytes = size_t(pixels) * sizeof(u16);
    const u16* end = src + pixels;
    const size_t count = src <= end ? bytes / sizeof(u16) : 0;
    for (size_t i = 0; i < count; ++i, ++src, dst += 4)
    {
        u32 pixel = *src;
        dst[0] = static_cast<u8>(static_cast<u8>(pixel >> 8) << 4);
        dst[1] = static_cast<u8>(static_cast<u8>(pixel >> 4) << 4);
        dst[2] = static_cast<u8>(pixel << 4);
        dst[3] = static_cast<u8>(static_cast<u8>(pixel >> 12) << 4);
    }
}

// @decomp va=0x1401ba1a0 symbol=ImageLoader_RG88ToRGBA8888 status=cleaned name=ImageLoader::RG88ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RG88ToRGBA8888(const u8* src, u8* dst, s32 pixels)
{
    const u8* end = src + pixels * 2;
    for (; src < end; src += 2, dst += 4)
    {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = 0;
        dst[3] = 0;
    }
}

// @decomp va=0x1401ba1f0 symbol=ImageLoader_RGBA16161616ToRGBA8888 status=cleaned name=ImageLoader::RGBA16161616ToRGBA8888 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA16161616ToRGBA8888(const u16* src, u8* dst, s32 pixels)
{
    const u16* end = src + pixels * 4;
    for (; src < end; dst += 4)
    {
        u16 c0 = src[0];
        dst[0] = static_cast<u8>(0xff0 < (c0 & 0xfff0) ? 255 : (c0 >> 4));
        u16 c1 = src[1];
        dst[1] = static_cast<u8>(0xff0 < (c1 & 0xfff0) ? 255 : (c1 >> 4));
        u16 c2 = src[2];
        dst[2] = static_cast<u8>(0xff0 < (c2 & 0xfff0) ? 255 : (c2 >> 4));
        s32 alpha = src[3];
        src += 4;
        dst[3] = static_cast<u8>(alpha >> 8);
    }
}
