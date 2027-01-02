// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct FovParams { float first, yaw, second, fourth, roll; };
extern "C" FovParams g_FovParams_14D4108A8;
}

// @decomp va=0x14097b520 size=155 status=cleaned symbol=Hud_SetViewParams_14097B520 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetViewParams_14097B520(void*, float fovA, float yaw, float fovB, float extra, float roll)
{
    const float degToRad = 0.01745329238474369f;
    FovParams p;
    p.first = (1.0f > fovA ? 1.0f : (89.0f < fovA ? 89.0f : fovA)) * degToRad;
    float b = 1.0f > fovB ? 1.0f : (89.0f < fovB ? 89.0f : fovB);
    p.second = b * degToRad;
    p.yaw = yaw;
    p.fourth = extra;
    p.roll = roll;
    g_FovParams_14D4108A8 = p;
}
