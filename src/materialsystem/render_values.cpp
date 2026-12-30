// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include "mathlib/vector.h"
#include <math.h>

namespace
{
struct RenderState
{
    Vector origin;
    float nearPlane, farPlane;
};
struct ResourceView
{
    byte pad[0x1c];
    bool ready;
    byte pad1d[3];
};
struct ResourceSlot
{
    byte data[0xb8];
};
}

extern "C" RenderState g_RenderState_1635A7900;
extern "C" void* g_Resources_167ED7BA0;
extern "C" ResourceSlot g_ResourceSlots_167D40BD8[];

// @decomp va=0x1403e9940 size=55 symbol=SetRenderPlanes status=cleaned
extern "C" DECOMP_NOINLINE void SetRenderPlanes(const Vector& origin, void*, float nearPlane, float farPlane)
{
    g_RenderState_1635A7900.origin.x = origin.x;
    g_RenderState_1635A7900.origin.y = origin.y;
    g_RenderState_1635A7900.origin.z = origin.z;
    g_RenderState_1635A7900.nearPlane = nearPlane;
    g_RenderState_1635A7900.farPlane = farPlane;
}

// @decomp va=0x1403f7ec0 size=64 symbol=CompareRenderDepth status=cleaned
extern "C" DECOMP_NOINLINE int CompareRenderDepth(const Vector& left, const Vector& right)
{
    float diff = float(fabs(double(left.z - right.z)));
    if (diff <= 0.001f)
        return 0;
    return right.z > left.z ? -1 : 1;
}

// @decomp va=0x140441b90 size=57 symbol=IsResourceViewReady status=cleaned
extern "C" DECOMP_NOINLINE bool IsResourceViewReady(size_t handle, int index)
{
    if (!g_Resources_167ED7BA0)
        return true;
    auto view = reinterpret_cast<ResourceView*>(&g_ResourceSlots_167D40BD8[handle & 511]) + index;
    if (view && !view->ready)
        return false;
    return true;
}
