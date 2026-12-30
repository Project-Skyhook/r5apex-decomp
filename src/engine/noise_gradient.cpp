// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace GradientNoise
{
struct Point
{
    float x, y, z;
};
extern "C" Point g_Gradients_141719FF0[12];

}

using namespace GradientNoise;

// @decomp va=0x1402b3510 symbol=Gradient_1402B3510 status=cleaned name=Gradient subsys=engine_core
extern "C" DECOMP_NOINLINE float Gradient_1402B3510(int x, int y, int z, const Point& p)
{
    unsigned key = (x & 1023u) | (((y | z) & 1023u) << 10);
    unsigned h = _rotl(key * 0xcc9e2d51u, 15) * 0x1b873593u;
    h = (_rotl(h, 13) * 5u + 0xe6546b64u) ^ 4u;
    h = (h ^ (h >> 16)) * 0x85ebca6bu;
    h = (h ^ (h >> 13)) * 0xc2b2ae35u;
    h ^= h >> 16;
    const Point& g = g_Gradients_141719FF0[h % 12];
    return (p.x - x) * g.x + (p.y - y) * g.y + (p.z - z) * g.z;
}
