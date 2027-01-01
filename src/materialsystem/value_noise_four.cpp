// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ScalarValueNoise
{
extern "C"
{
    extern const float g_FractionScale_1415BB2D0;
    extern const __m128 g_NoiseZeros_14130D870;
    extern const __m128 g_NoiseBias_14171AEC0;
    extern const __m128 g_NoiseCellMask_14171BAD0;
    extern const s32 g_NoisePermutationX_14130D9C0[256];
    extern const s32 g_NoisePermutationY_14130E1C0[256];
    extern const s32 g_NoisePermutationZ_14130E5C0[256];
    extern const float g_NoiseValues_14130DDC0[256];
    extern const __m128 g_NoiseHalf_14130D8B0;
    extern const __m128 g_NoiseDouble_14130C860;
}

// The bias packs an eight-bit cell index and an eight-bit fraction in each lane.
FORCEINLINE __m128 EncodeCoordinates(const __m128* coordinates)
{
    const __m128 value = _mm_add_ps(*coordinates, g_NoiseBias_14171AEC0);
    return _mm_and_ps(g_NoiseCellMask_14171BAD0, value);
}

template<int Lane>
FORCEINLINE u32 Coordinate(const __m128& value)
{
    return value.m128_u32[Lane];
}

template<int Lane>
FORCEINLINE void SampleCorner(__m128& output, s32 x, s32 y, s32 z)
{
    const s32 a = g_NoisePermutationX_14130D9C0[x & 0xff];
    const s32 b = g_NoisePermutationY_14130E1C0[(y + a) & 0xff];
    const s32 c = g_NoisePermutationZ_14130E5C0[(z + b) & 0xff];
    output.m128_f32[Lane] = g_NoiseValues_14130DDC0[c];
}

FORCEINLINE __m128 Interpolate(__m128 low, __m128 high, __m128 fraction)
{
    return _mm_add_ps(low, _mm_mul_ps(fraction, _mm_sub_ps(high, low)));
}

} // namespace ScalarValueNoise

// @decomp va=0x140434490 size=2625 symbol=SampleValueNoise4_140434490 status=cleaned name=SampleValueNoise4 subsys=rendering
extern "C" DECOMP_NOINLINE __m128 SampleValueNoise4_140434490(
    const __m128& x, const __m128& y, const __m128& z)
{
    using namespace ScalarValueNoise;
    const __m128 encodedX = EncodeCoordinates(&x);
    const __m128 encodedY = EncodeCoordinates(&y);
    const __m128 encodedZ = EncodeCoordinates(&z);

    __m128 xx0y0z0 = g_NoiseZeros_14130D870;
    __m128 xx0y0z1 = g_NoiseZeros_14130D870;
    __m128 xx0y1z0 = g_NoiseZeros_14130D870;
    __m128 xx0y1z1 = g_NoiseZeros_14130D870;
    __m128 xx1y0z0 = g_NoiseZeros_14130D870;
    __m128 xx1y0z1 = g_NoiseZeros_14130D870;
    __m128 xx1y1z0 = g_NoiseZeros_14130D870;
    __m128 xx1y1z1 = g_NoiseZeros_14130D870;
    // Collect one value per lane for each of the eight lattice corners.
    __m128 fractionX = g_NoiseZeros_14130D870;
    __m128 fractionY = g_NoiseZeros_14130D870;
    __m128 fractionZ = g_NoiseZeros_14130D870;
    {
        u32 x = Coordinate<0>(encodedX);
        u32 y = Coordinate<0>(encodedY);
        u32 z = Coordinate<0>(encodedZ);
        fractionX.m128_f32[0] = (x & 0xff) * g_FractionScale_1415BB2D0;
        fractionY.m128_f32[0] = (y & 0xff) * g_FractionScale_1415BB2D0;
        fractionZ.m128_f32[0] = (z & 0xff) * g_FractionScale_1415BB2D0;
        x >>= 8;
        y >>= 8;
        z >>= 8;
        SampleCorner<0>(xx0y0z0, x, y, z);
        SampleCorner<0>(xx0y0z1, x, y, z + 1);
        SampleCorner<0>(xx0y1z0, x, y + 1, z);
        SampleCorner<0>(xx0y1z1, x, y + 1, z + 1);
        SampleCorner<0>(xx1y0z0, x + 1, y, z);
        SampleCorner<0>(xx1y0z1, x + 1, y, z + 1);
        SampleCorner<0>(xx1y1z0, x + 1, y + 1, z);
        SampleCorner<0>(xx1y1z1, x + 1, y + 1, z + 1);
    }

    {
        u32 x = Coordinate<1>(encodedX);
        u32 y = Coordinate<1>(encodedY);
        u32 z = Coordinate<1>(encodedZ);
        fractionX.m128_f32[1] = (x & 0xff) * g_FractionScale_1415BB2D0;
        fractionY.m128_f32[1] = (y & 0xff) * g_FractionScale_1415BB2D0;
        fractionZ.m128_f32[1] = (z & 0xff) * g_FractionScale_1415BB2D0;
        x >>= 8;
        y >>= 8;
        z >>= 8;
        SampleCorner<1>(xx0y0z0, x, y, z);
        SampleCorner<1>(xx0y0z1, x, y, z + 1);
        SampleCorner<1>(xx0y1z0, x, y + 1, z);
        SampleCorner<1>(xx0y1z1, x, y + 1, z + 1);
        SampleCorner<1>(xx1y0z0, x + 1, y, z);
        SampleCorner<1>(xx1y0z1, x + 1, y, z + 1);
        SampleCorner<1>(xx1y1z0, x + 1, y + 1, z);
        SampleCorner<1>(xx1y1z1, x + 1, y + 1, z + 1);
    }

    {
        u32 x = Coordinate<2>(encodedX);
        u32 y = Coordinate<2>(encodedY);
        u32 z = Coordinate<2>(encodedZ);
        fractionX.m128_f32[2] = (x & 0xff) * g_FractionScale_1415BB2D0;
        fractionY.m128_f32[2] = (y & 0xff) * g_FractionScale_1415BB2D0;
        fractionZ.m128_f32[2] = (z & 0xff) * g_FractionScale_1415BB2D0;
        x >>= 8;
        y >>= 8;
        z >>= 8;
        SampleCorner<2>(xx0y0z0, x, y, z);
        SampleCorner<2>(xx0y0z1, x, y, z + 1);
        SampleCorner<2>(xx0y1z0, x, y + 1, z);
        SampleCorner<2>(xx0y1z1, x, y + 1, z + 1);
        SampleCorner<2>(xx1y0z0, x + 1, y, z);
        SampleCorner<2>(xx1y0z1, x + 1, y, z + 1);
        SampleCorner<2>(xx1y1z0, x + 1, y + 1, z);
        SampleCorner<2>(xx1y1z1, x + 1, y + 1, z + 1);
    }

    {
        u32 x = Coordinate<3>(encodedX);
        u32 y = Coordinate<3>(encodedY);
        u32 z = Coordinate<3>(encodedZ);
        fractionX.m128_f32[3] = (x & 0xff) * g_FractionScale_1415BB2D0;
        fractionY.m128_f32[3] = (y & 0xff) * g_FractionScale_1415BB2D0;
        fractionZ.m128_f32[3] = (z & 0xff) * g_FractionScale_1415BB2D0;
        x >>= 8;
        y >>= 8;
        z >>= 8;
        SampleCorner<3>(xx0y0z0, x, y, z);
        SampleCorner<3>(xx0y0z1, x, y, z + 1);
        SampleCorner<3>(xx0y1z0, x, y + 1, z);
        SampleCorner<3>(xx0y1z1, x, y + 1, z + 1);
        SampleCorner<3>(xx1y0z0, x + 1, y, z);
        SampleCorner<3>(xx1y0z1, x + 1, y, z + 1);
        SampleCorner<3>(xx1y1z0, x + 1, y + 1, z);
        SampleCorner<3>(xx1y1z1, x + 1, y + 1, z + 1);
    }

    // Interpolate across X, then Y, then Z.
    const __m128 xX00 = Interpolate(xx0y0z0, xx1y0z0, fractionX);
    const __m128 xX01 = Interpolate(xx0y0z1, xx1y0z1, fractionX);
    const __m128 xX10 = Interpolate(xx0y1z0, xx1y1z0, fractionX);
    const __m128 xX11 = Interpolate(xx0y1z1, xx1y1z1, fractionX);
    const __m128 xY0 = Interpolate(xX00, xX10, fractionY);
    const __m128 xY1 = Interpolate(xX01, xX11, fractionY);
    const __m128 value = Interpolate(xY0, xY1, fractionZ);
    return _mm_mul_ps(_mm_sub_ps(value, g_NoiseHalf_14130D8B0), g_NoiseDouble_14130C860);
}
