// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CheckTitanMoveGoal implementation.
#include "tier0/platform.h"

struct Vector { float x, y, z; };
struct Goal
{
    byte pad[0xb14];
    float radius;
    float expires;
    byte gap[8];
    Vector point;
};

extern "C" float* g_Globals_14D4EC368;
extern "C" void UpdatePosition_140D00790(byte*);

// @decomp va=0x14102e410 symbol=CheckTitanMoveGoal_14102E410 status=cleaned name=CheckTitanMoveGoal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int CheckTitanMoveGoal_14102E410(byte* self)
{
    using GetGoal = Goal* (*)(byte*);
    Goal* goal = (*reinterpret_cast<GetGoal**>(self))[0x480 / 8](self);
    if (goal && goal->expires > g_Globals_14D4EC368[4])
    {
        if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            UpdatePosition_140D00790(self);
        const Vector& origin = *reinterpret_cast<const Vector*>(self + 0x450);
        float x = goal->point.x - origin.x;
        float y = goal->point.y - origin.y;
        float z = goal->point.z - origin.z;
        if (x*x + y*y + z*z > goal->radius * goal->radius)
        {
            Vector& point = *reinterpret_cast<Vector*>(self + 0x5e4c);
            point.x = goal->point.x;
            point.y = goal->point.y;
            point.z = goal->point.z;
            return 90;
        }
    }
    else if (self[0x5a96])
    {
        self[0x5a96] = 0;
    }
    return 0;
}
