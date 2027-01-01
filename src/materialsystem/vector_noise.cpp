// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace VectorNoise
{
struct FourVectors
{
    __m128 x;
    __m128 y;
    __m128 z;
};

extern "C"
{
    extern const float g_FractionScale_1415BB2D0;
    extern const __m128 g_NoiseZeros_14130D870;
    extern const __m128 g_NoiseBias_14171AEC0;
    extern const __m128 g_NoiseCellMask_14171BAD0;
    extern const s32 g_NoisePermutationX_14130D9C0[256];
    extern const s32 g_NoisePermutationY_14130E1C0[256];
    extern const s32 g_NoisePermutationZ_14130E5C0[256];
    extern const float g_NoiseGradients_14171AED0[768];
}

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
FORCEINLINE void SampleCorner(__m128& outX, __m128& outY, __m128& outZ, s32 x, s32 y, s32 z)
{
    const s32 a = g_NoisePermutationX_14130D9C0[x & 0xff];
    const s32 b = g_NoisePermutationY_14130E1C0[(y + a) & 0xff];
    const s32 c = g_NoisePermutationZ_14130E5C0[(z + b) & 0xff];
    const float* gradient = g_NoiseGradients_14171AED0 + c * 3;
    outX.m128_f32[Lane] = gradient[0];
    outY.m128_f32[Lane] = gradient[1];
    outZ.m128_f32[Lane] = gradient[2];
}

FORCEINLINE __m128 Interpolate(__m128 low, __m128 high, __m128 fraction)
{
    return _mm_add_ps(low, _mm_mul_ps(fraction, _mm_sub_ps(high, low)));
}

} // namespace VectorNoise

// @decomp va=0x140434ee0 size=4761 symbol=SampleVectorNoise_140434EE0 status=cleaned name=SampleVectorNoise subsys=rendering
extern "C" DECOMP_NOINLINE VectorNoise::FourVectors SampleVectorNoise_140434EE0(
    const __m128& x, const __m128& y, const __m128& z)
{
    using namespace VectorNoise;
    FourVectors out;
    const __m128 encodedX = EncodeCoordinates(&x);
    const __m128 encodedY = EncodeCoordinates(&y);
    const __m128 encodedZ = EncodeCoordinates(&z);

    // Each lane samples a different point. The low byte gives its fraction within the cell.
    __m128 xx0y0z0 = g_NoiseZeros_14130D870;
    __m128 xx0y0z1 = g_NoiseZeros_14130D870;
    __m128 xx0y1z0 = g_NoiseZeros_14130D870;
    __m128 xx0y1z1 = g_NoiseZeros_14130D870;
    __m128 xx1y0z0 = g_NoiseZeros_14130D870;
    __m128 xx1y0z1 = g_NoiseZeros_14130D870;
    __m128 xx1y1z0 = g_NoiseZeros_14130D870;
    __m128 xx1y1z1 = g_NoiseZeros_14130D870;
    __m128 yx0y0z0 = g_NoiseZeros_14130D870;
    __m128 yx0y0z1 = g_NoiseZeros_14130D870;
    __m128 yx0y1z0 = g_NoiseZeros_14130D870;
    __m128 yx0y1z1 = g_NoiseZeros_14130D870;
    __m128 yx1y0z0 = g_NoiseZeros_14130D870;
    __m128 yx1y0z1 = g_NoiseZeros_14130D870;
    __m128 yx1y1z0 = g_NoiseZeros_14130D870;
    __m128 yx1y1z1 = g_NoiseZeros_14130D870;
    __m128 zx0y0z0 = g_NoiseZeros_14130D870;
    __m128 zx0y0z1 = g_NoiseZeros_14130D870;
    __m128 zx0y1z0 = g_NoiseZeros_14130D870;
    __m128 zx0y1z1 = g_NoiseZeros_14130D870;
    __m128 zx1y0z0 = g_NoiseZeros_14130D870;
    __m128 zx1y0z1 = g_NoiseZeros_14130D870;
    __m128 zx1y1z0 = g_NoiseZeros_14130D870;
    __m128 zx1y1z1 = g_NoiseZeros_14130D870;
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
        SampleCorner<0>(xx0y0z0, yx0y0z0, zx0y0z0, x, y, z);
        SampleCorner<0>(xx0y0z1, yx0y0z1, zx0y0z1, x, y, z + 1);
        SampleCorner<0>(xx0y1z0, yx0y1z0, zx0y1z0, x, y + 1, z);
        SampleCorner<0>(xx0y1z1, yx0y1z1, zx0y1z1, x, y + 1, z + 1);
        SampleCorner<0>(xx1y0z0, yx1y0z0, zx1y0z0, x + 1, y, z);
        SampleCorner<0>(xx1y0z1, yx1y0z1, zx1y0z1, x + 1, y, z + 1);
        SampleCorner<0>(xx1y1z0, yx1y1z0, zx1y1z0, x + 1, y + 1, z);
        SampleCorner<0>(xx1y1z1, yx1y1z1, zx1y1z1, x + 1, y + 1, z + 1);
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
        SampleCorner<1>(xx0y0z0, yx0y0z0, zx0y0z0, x, y, z);
        SampleCorner<1>(xx0y0z1, yx0y0z1, zx0y0z1, x, y, z + 1);
        SampleCorner<1>(xx0y1z0, yx0y1z0, zx0y1z0, x, y + 1, z);
        SampleCorner<1>(xx0y1z1, yx0y1z1, zx0y1z1, x, y + 1, z + 1);
        SampleCorner<1>(xx1y0z0, yx1y0z0, zx1y0z0, x + 1, y, z);
        SampleCorner<1>(xx1y0z1, yx1y0z1, zx1y0z1, x + 1, y, z + 1);
        SampleCorner<1>(xx1y1z0, yx1y1z0, zx1y1z0, x + 1, y + 1, z);
        SampleCorner<1>(xx1y1z1, yx1y1z1, zx1y1z1, x + 1, y + 1, z + 1);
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
        SampleCorner<2>(xx0y0z0, yx0y0z0, zx0y0z0, x, y, z);
        SampleCorner<2>(xx0y0z1, yx0y0z1, zx0y0z1, x, y, z + 1);
        SampleCorner<2>(xx0y1z0, yx0y1z0, zx0y1z0, x, y + 1, z);
        SampleCorner<2>(xx0y1z1, yx0y1z1, zx0y1z1, x, y + 1, z + 1);
        SampleCorner<2>(xx1y0z0, yx1y0z0, zx1y0z0, x + 1, y, z);
        SampleCorner<2>(xx1y0z1, yx1y0z1, zx1y0z1, x + 1, y, z + 1);
        SampleCorner<2>(xx1y1z0, yx1y1z0, zx1y1z0, x + 1, y + 1, z);
        SampleCorner<2>(xx1y1z1, yx1y1z1, zx1y1z1, x + 1, y + 1, z + 1);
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
        SampleCorner<3>(xx0y0z0, yx0y0z0, zx0y0z0, x, y, z);
        SampleCorner<3>(xx0y0z1, yx0y0z1, zx0y0z1, x, y, z + 1);
        SampleCorner<3>(xx0y1z0, yx0y1z0, zx0y1z0, x, y + 1, z);
        SampleCorner<3>(xx0y1z1, yx0y1z1, zx0y1z1, x, y + 1, z + 1);
        SampleCorner<3>(xx1y0z0, yx1y0z0, zx1y0z0, x + 1, y, z);
        SampleCorner<3>(xx1y0z1, yx1y0z1, zx1y0z1, x + 1, y, z + 1);
        SampleCorner<3>(xx1y1z0, yx1y1z0, zx1y1z0, x + 1, y + 1, z);
        SampleCorner<3>(xx1y1z1, yx1y1z1, zx1y1z1, x + 1, y + 1, z + 1);
    }

    const __m128 xX00 = Interpolate(xx0y0z0, xx1y0z0, fractionX);
    const __m128 xX01 = Interpolate(xx0y0z1, xx1y0z1, fractionX);
    const __m128 xX10 = Interpolate(xx0y1z0, xx1y1z0, fractionX);
    const __m128 xX11 = Interpolate(xx0y1z1, xx1y1z1, fractionX);
    const __m128 xY0 = Interpolate(xX00, xX10, fractionY);
    const __m128 xY1 = Interpolate(xX01, xX11, fractionY);
    out.x = Interpolate(xY0, xY1, fractionZ);
    const __m128 yX00 = Interpolate(yx0y0z0, yx1y0z0, fractionX);
    const __m128 yX01 = Interpolate(yx0y0z1, yx1y0z1, fractionX);
    const __m128 yX10 = Interpolate(yx0y1z0, yx1y1z0, fractionX);
    const __m128 yX11 = Interpolate(yx0y1z1, yx1y1z1, fractionX);
    const __m128 yY0 = Interpolate(yX00, yX10, fractionY);
    const __m128 yY1 = Interpolate(yX01, yX11, fractionY);
    out.y = Interpolate(yY0, yY1, fractionZ);
    const __m128 zX00 = Interpolate(zx0y0z0, zx1y0z0, fractionX);
    const __m128 zX01 = Interpolate(zx0y0z1, zx1y0z1, fractionX);
    const __m128 zX10 = Interpolate(zx0y1z0, zx1y1z0, fractionX);
    const __m128 zX11 = Interpolate(zx0y1z1, zx1y1z1, fractionX);
    const __m128 zY0 = Interpolate(zX00, zX10, fractionY);
    const __m128 zY1 = Interpolate(zX01, zX11, fractionY);
    out.z = Interpolate(zY0, zY1, fractionZ);
    return out;
}
