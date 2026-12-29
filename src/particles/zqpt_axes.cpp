// Debug overlay: draws a 3D cross marker at an origin.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[5];
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

// @decomp va=0x140b76e70 symbol=Cross3D_140B76E70 status=cleaned name=NDebugOverlay_Client::Cross3D subsys=particles
extern "C" DECOMP_NOINLINE void Cross3D_140B76E70(const Vector& origin, float size,
    int r, int g, int b, bool noDepthTest, float duration)
{
    Vector x[2] = {{origin.x - size, origin.y - 0.0f, origin.z - 0.0f},
                   {origin.x + size, origin.y + 0.0f, origin.z + 0.0f}};
    Line(x[1], x[0], r, g, b, noDepthTest, duration);
    Vector y[2] = {{origin.x - 0.0f, origin.y - size, origin.z - 0.0f},
                   {origin.x + 0.0f, origin.y + size, origin.z + 0.0f}};
    Line(y[1], y[0], r, g, b, noDepthTest, duration);
    Vector z[2] = {{origin.x - 0.0f, origin.y - 0.0f, origin.z - size},
                   {origin.x + 0.0f, origin.y + 0.0f, origin.z + size}};
    Line(z[1], z[0], r, g, b, noDepthTest, duration);
}
