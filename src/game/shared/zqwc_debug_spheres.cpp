// Shared weapons: draws debug spheres across a position range.
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Context
{
    unsigned char pad[0x50];
    float time;
};
struct SphereRange
{
    unsigned char pad[0x78];
    float outer, inner;
    unsigned char gap[0x18];
    int index;
};
struct Color { unsigned char r, g, b, a; };
extern "C" void GetPosition_140B17CA0(Context*, int, float, Vector*);
extern "C" void DrawSphere_140336AB0(const Vector*, float, int, int, Color, bool);
}

// @decomp va=0x140ab31c0 symbol=DrawSphereRange_140AB31C0 status=cleaned name=DrawSphereRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DrawSphereRange_140AB31C0(const SphereRange* range, Context* context)
{
    Vector position;
    GetPosition_140B17CA0(context, range->index, context->time, &position);
    DrawSphere_140336AB0(&position, range->outer, 16, 8, Color{ 192, 192, 0, 255 }, false);
    DrawSphere_140336AB0(&position, range->inner, 16, 8, Color{ 128, 128, 0, 255 }, false);
}
