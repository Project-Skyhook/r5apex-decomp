#pragma once
#include "tier0/platform.h"

namespace SurfaceProjection
{
struct Projection
{
    float unitSize, inverseSize, width, height;
    float xScale, yScale, xRange, xGain, yRange, yGain, depth;
};
struct Vector { float x, y, z; };
struct Vertex
{
    Vector point;
    u32 color;
    float u, v;
};

struct Point { float x, y; };

static_assert(sizeof(Vertex) == 24, "Projected vertex stride");
static_assert(offsetof(Projection, inverseSize) == 4, "Projection scale offset");

extern "C" Vertex* ProjectQuad_14053EB80(Vertex* dst, Projection* view,
    const Point& lo, const Point& hi, float z, const Point& uv0, const Point& uv1, const u32* color);
}
