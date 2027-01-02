// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include <cassert>
#include <cstring>

// The engine saturates infinities and maps NaNs to signed zero.
static DECOMP_NOINLINE u16 FloatToHalf_1401BA2B0(float value)
{
    if (value > 65504.0f)
        value = 65504.0f;
    else if (value < -65504.0f)
        value = -65504.0f;

    u32 bits;
    std::memcpy(&bits, &value, sizeof(bits));
    struct Half
    {
        u16 fraction : 10;
        u16 exponent : 5;
        u16 sign : 1;
        u16 Raw() const
        {
            u16 result;
            std::memcpy(&result, this, sizeof(result));
            return result;
        }
    } out{};
    static_assert(sizeof(Half) == sizeof(u16), "Half width");
    std::memcpy(&out, &bits, sizeof(out));
    out.sign = bits >> 31;
    const unsigned exp = (bits >> 23) & 255;
    if (exp == 0 || exp == 255)
    {
        if (exp == 255 && !(bits & 0x7fffff))
        {
            out.exponent = 30;
            out.fraction = 1023;
        }
        else
        {
            out.fraction = 0;
            out.exponent = 0;
        }
        return out.Raw();
    }
    bits += bits & 0x1000;
    const int e = static_cast<int>((bits >> 23) & 255) - 127;
    if (e < -24)
    {
        out.fraction = 0;
        out.exponent = 0;
    }
    if (e < -14)
    {
        const int shift = -14 - e;
        out.exponent = 0;
        if (shift >= 1 && shift <= 10)
            out.fraction = ((bits & 0x7fffff) >> (13 + shift)) + (1u << (10 - shift));
    }
    else if (e > 15)
    {
        out.exponent = 30;
        out.fraction = 1023;
    }
    else
    {
        out.exponent = e + 15;
        out.fraction = bits >> 13;
    }
    return out.Raw();
}

// @decomp va=0x1401b8e90 symbol=Color_RGBA8ToHalf4 status=cleaned name=Color_RGBA8ToHalf4 subsys=engine_core
extern "C" DECOMP_NOINLINE void Color_RGBA8ToHalf4(const u8* src, u16* dst, s32 count)
{
    assert(count >= 0 && count <= 0x1fffffff);
    const u8* end = src + count * 4;
    while (src < end)
    {
        dst[0] = FloatToHalf_1401BA2B0((f32)src[0] * (1.0f / 255.0f));
        dst[1] = FloatToHalf_1401BA2B0((f32)src[1] * (1.0f / 255.0f));
        dst[2] = FloatToHalf_1401BA2B0((f32)src[2] * (1.0f / 255.0f));
        dst[3] = FloatToHalf_1401BA2B0((f32)src[3] * (1.0f / 255.0f));
        src += 4;
        dst += 4;
    }
}
