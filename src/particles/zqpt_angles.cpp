// Debug overlay: draws coordinate axes oriented by Euler angles.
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

extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

// @decomp va=0x140b77bc0 symbol=DrawAxis_140B77BC0 status=cleaned name=NDebugOverlay_Client::Axis subsys=particles
extern "C" DECOMP_NOINLINE void DrawAxis_140B77BC0(const Vector& origin, const Vector& angles, float size,
    bool noDepthTest, float duration)
{
    Vector forward, right, up;
    AngleVectors_14042C3A0(angles, &forward, &right, &up);
    forward = {origin.x + forward.x * size, origin.y + forward.y * size, origin.z + forward.z * size};
    right = {origin.x - right.x * size, origin.y - right.y * size, origin.z - right.z * size};
    up = {origin.x + up.x * size, origin.y + up.y * size, origin.z + up.z * size};

    Line(origin, forward, 255, 0, 0, noDepthTest, duration);
    Line(origin, right, 0, 255, 0, noDepthTest, duration);
    Line(origin, up, 0, 0, 255, noDepthTest, duration);
}
