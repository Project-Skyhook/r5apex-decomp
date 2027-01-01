// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace PerlinNoise
{
extern "C"
{
    float Floor_141201848(float);
    extern const s32 g_PerlinPermutation_141367260[256];
}

FORCEINLINE s32 TruncateCoordinate(float value)
{
    return static_cast<s32>(value);
}

FORCEINLINE s32 Permute(s32 index)
{
    return g_PerlinPermutation_141367260[index & 0xff];
}

// Use the low 32 bits of the sum before wrapping the table index to one byte.
FORCEINLINE s32 AddCellOffset(s32 index, s32 delta)
{
    return static_cast<s32>(static_cast<u32>(index) + static_cast<u32>(delta));
}

FORCEINLINE float Fade(float t)
{
    return (t * t * t) * ((t * 6.0f - 15.0f) * t + 10.0f);
}

FORCEINLINE float Interpolate(float weight, float low, float high)
{
    return low + weight * (high - low);
}

template<bool Upper = false>
FORCEINLINE float Gradient(s32 hash, float x, float y, float z)
{
    const u32 h = static_cast<u32>(hash) & 15;
    const float first = h < 8 ? x : y;
    const float second = h < 4 ? y : (h == 12 || h == 14 ? x : Upper ? z - 1.0f : z);
    const float u = (hash & 1) ? -first : first;
    const float v = (hash & 2) ? -second : second;
    return v + u;
}

// @decomp va=0x140430f20 size=1219 symbol=PerlinNoise_3D status=cleaned name=PerlinNoise3D subsys=rendering
// Positions are finite world coordinates whose cell indices fit in a signed 32-bit integer.
extern "C" DECOMP_NOINLINE float PerlinNoise_3D(const Vector* position)
{
    float x = position->x;
    const float xFloor = Floor_141201848(x);
    float y = position->y;
    const float yFloor = Floor_141201848(y);
    float z = position->z;
    const float zFloor = Floor_141201848(z);

    const s32 yCell = TruncateCoordinate(yFloor);
    x -= xFloor;
    z -= zFloor;
    const s32 zCell = TruncateCoordinate(zFloor);
    const float u = Fade(x);
    y -= yFloor;
    const float v = Fade(y);
    const s32 xCell = TruncateCoordinate(xFloor) & 255;
    const s32 a = AddCellOffset(Permute(xCell), yCell);
    const s32 ab = AddCellOffset(Permute(AddCellOffset(a, 1)), zCell);
    const s32 aa = AddCellOffset(Permute(a), zCell);
    const float w = Fade(z);
    const s32 b = AddCellOffset(Permute(AddCellOffset(xCell, 1)), yCell);
    const s32 ba = AddCellOffset(Permute(b), zCell);
    const s32 bb = AddCellOffset(Permute(AddCellOffset(b, 1)), zCell);

    // Evaluate the eight cell gradients before interpolating the three axes.
    const float g000 = Gradient(Permute(aa), x, y, z);
    const float g100 = Gradient(Permute(ba), x - 1.0f, y, z);
    const float g010 = Gradient(Permute(ab), x, y - 1.0f, z);
    const float g110 = Gradient(Permute(bb), x - 1.0f, y - 1.0f, z);
    const float g001 = Gradient<true>(Permute(AddCellOffset(aa, 1)), x, y, z);
    const float g101 = Gradient<true>(Permute(AddCellOffset(ba, 1)), x - 1.0f, y, z);
    const float g011 = Gradient<true>(Permute(AddCellOffset(ab, 1)), x, y - 1.0f, z);
    const float g111 = Gradient<true>(Permute(AddCellOffset(bb, 1)), x - 1.0f, y - 1.0f, z);

    const float xy00 = Interpolate(u, g000, g100);
    const float xy10 = Interpolate(u, g010, g110);
    const float xy01 = Interpolate(u, g001, g101);
    const float xy11 = Interpolate(u, g011, g111);
    const float z0 = Interpolate(v, xy00, xy10);
    const float z1 = Interpolate(v, xy01, xy11);
    return Interpolate(w, z0, z1);
}

} // namespace PerlinNoise
