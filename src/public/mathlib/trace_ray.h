#pragma once

#include "mathlib/vector.h"

namespace Collision
{
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad1[8];
    int group;
    int flags;
    byte tail[8];
};

static_assert(sizeof(Ray) == 0x70, "Trace ray layout");

extern "C" void InitRay_140229510(Ray* ray, const Vector* start, const Vector* end,
    const Vector* mins, const Vector* maxs, const Vector* up);
}
