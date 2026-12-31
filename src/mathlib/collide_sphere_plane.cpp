#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Sphere
{
    byte pad[0x80];
    float* position;
    byte pad2[0x2E90 - 0x88];
    float radius;
};

struct Shape
{
    byte pad[0x78];
    float* rotation;
    float* position;
    byte pad2[0x2E90 - 0x88];
    float parameters[4];
};

struct Contact
{
    float position[4];
    float normal[4];
    float depth;
};
}

// @decomp va=0x140a82050 symbol=CollideSpherePlane_140A82050 status=cleaned name=sub_140a82050 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CollideSpherePlane_140A82050(Sphere* sphere, Shape* plane, int, Contact* contact)
{
    const float* center = sphere->position;
    float depth = plane->parameters[3] - (center[0] * plane->parameters[0] + center[1] * plane->parameters[1] + center[2] * plane->parameters[2]) + sphere->radius;
    if (depth >= 0)
    {
        contact->normal[0] = plane->parameters[0];
        contact->normal[1] = plane->parameters[1];
        contact->normal[2] = plane->parameters[2];
        contact->position[0] = sphere->position[0] - PointerOps::ThroughCarry(sphere)->radius * plane->parameters[0];
        PointerOps::ThroughCarry(contact)->position[1] = sphere->position[1] - sphere->radius * plane->parameters[1];
        contact->position[2] = sphere->position[2] - sphere->radius * plane->parameters[2];
        contact->depth = depth;
        return 1;
    }
    return 0;
}
