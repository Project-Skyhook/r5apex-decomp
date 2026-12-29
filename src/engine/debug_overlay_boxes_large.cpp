// Source Engine: Queues a debug overlay oriented bounding box at the given origin.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Vec { float x, y, z; };
struct Transform { float m[3][4]; };
}

extern "C" void DrawBox_140207980(const Transform&, const Vec&, const Vec&, const Vec&, int, int, int, bool, float);

// @decomp va=0x140207ae0 symbol=DrawBoxAtOrigin_140207AE0 status=cleaned name=DrawBoxAtOrigin subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawBoxAtOrigin_140207AE0(const Vec& origin, const Vec& mins, const Vec& maxs, const Vec& angles,
    int r, int g, int b, bool wireframe, float duration)
{
    Transform matrix = {};
    matrix.m[2][2] = matrix.m[1][1] = matrix.m[0][0] = 1.0f;
    matrix.m[0][3] = origin.x;
    matrix.m[1][3] = origin.y;
    matrix.m[2][3] = origin.z;
    DrawBox_140207980(matrix, mins, maxs, angles, r, g, b, wireframe, duration);
}
