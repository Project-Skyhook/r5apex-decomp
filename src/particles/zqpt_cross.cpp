// Debug overlay: draws a 3D cross marker bounded by mins and maxs.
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

// @decomp va=0x140b76c60 symbol=Cross3D_140B76C60 status=cleaned name=NDebugOverlay_Client::Cross3D subsys=particles
extern "C" DECOMP_NOINLINE void Cross3D_140B76C60(const Vector& origin, const Vector& mins, const Vector& maxs,
    int r, int g, int b, bool noDepthTest, float duration)
{
    Vector start = {origin.x + mins.x, origin.y + mins.y, origin.z + mins.z};
    Vector end = {origin.x + maxs.x, origin.y + maxs.y, origin.z + maxs.z};
    Line(start, end, r, g, b, noDepthTest, duration);

    float dx = maxs.x - mins.x;
    start.x += dx;
    end.x -= dx;
    Line(start, end, r, g, b, noDepthTest, duration);

    float dy = maxs.y - mins.y;
    start.y += dy;
    end.y -= dy;
    Line(start, end, r, g, b, noDepthTest, duration);

    dx = maxs.x - mins.x;
    start.x -= dx;
    end.x += dx;
    Line(start, end, r, g, b, noDepthTest, duration);
}
