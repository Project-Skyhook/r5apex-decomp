// @decomp-flags /fp:precise
// Source Engine: Triangle barycentric boundary hit test with edge flags.
#include "tier0/platform.h"
#include <float.h>
#include <math.h>

namespace
{
struct EdgeTestNode
{
    uint8_t pad_0000[0x30];
    uint32_t m_edgeFlags;
};

static FORCEINLINE bool AbsLE(float v, float eps)
{
    return static_cast<float>(fabs(static_cast<double>(v))) <= eps;
}
} // namespace

// @decomp va=0x140a709f0 symbol=Combat_BarycentricEdgeTest_140A709F0 status=cleaned name=Combat_BarycentricEdgeTest subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Combat_BarycentricEdgeTest_140A709F0(
    const EdgeTestNode* node,
    float u,
    float v)
{
    const float eps = FLT_EPSILON;
    const uint32_t edgeFlags = node->m_edgeFlags;

    if (!(edgeFlags & 0x04) && AbsLE(u, eps))
    {
        if ((edgeFlags & 0x08) && AbsLE(v, eps))
            return true;
        if ((edgeFlags & 0x20) && AbsLE(v - 1.0f, eps))
            return true;
        return false;
    }

    if (!(edgeFlags & 0x01) && AbsLE(v, eps))
    {
        if ((edgeFlags & 0x08) && AbsLE(u, eps))
            return true;
        if ((edgeFlags & 0x10) && AbsLE(u - 1.0f, eps))
            return true;
        return false;
    }

    if (!(edgeFlags & 0x02) && AbsLE((u + v) - 1.0f, eps))
    {
        if ((edgeFlags & 0x10) && AbsLE(v, eps))
            return true;
        if ((edgeFlags & 0x20) && AbsLE(u, eps))
            return true;
        return false;
    }

    return true;
}
