// @decomp-flags /fp:precise
// Source Engine: Computes skybox cube-face vertex positions and UV coordinates from face axis table.
#include "tier0/platform.h"

struct SkyVertex
{
    float pos[3];
    unsigned color;
    float u, v;
};

extern "C" const int g_skyAxes_1412FF640[6][3];

// @decomp va=0x14022b3f0 symbol=BuildSkyVertex_14022B3F0 status=cleaned name=BuildSkyVertex_14022B3F0 subsys=engine_core
extern "C" DECOMP_NOINLINE void BuildSkyVertex_14022B3F0(float s, float t, int face, const float* origin, float distance, SkyVertex* out)
{
    float radius = distance * 0.57735f;
    s = s < -1.f ? -1.f : s > 1.f ? 1.f : s;
    t = t < -1.f ? -1.f : t > 1.f ? 1.f : t;
    float offset[3] = {radius * s, radius * t, radius};
    float pos[3];
    for (int i = 0; i < 3; ++i)
    {
        int axis = g_skyAxes_1412FF640[face][i];
        if (axis < 0)
            pos[i] = -offset[-axis - 1];
        else
            pos[i] = offset[axis - 1];
        pos[i] += origin[i];
    }
    out->pos[0] = pos[0];
    out->pos[1] = pos[1];
    out->pos[2] = pos[2];
    out->color = 0xffffffff;
    out->u = float((s + 1) * 0.5);
    out->v = float(1.0 - float((t + 1) * 0.5));
}
