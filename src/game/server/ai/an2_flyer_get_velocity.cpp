// Server AI CNPC_Flyer helper: get flyer velocity.
#include "tier0/platform.h"

namespace
{
struct Position
{
    float x, y, z;
};
struct Flyer
{
    byte base[0x3e8];
    Position angles;
    byte state[0x6650 - 0x3f4];
    Position velocity;
};
}

// @decomp va=0x140ec1f10 symbol=GetFlyerVelocity status=cleaned name=CNPC_Flyer::vfunc_158 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GetFlyerVelocity(const Flyer* self, Position* linear, Position* angular)
{
    if (linear)
    {
        linear->x = self->velocity.x;
        linear->y = self->velocity.y;
        linear->z = self->velocity.z;
    }
    if (angular)
    {
        const Position angles = self->angles;
        angular->x = angles.z;
        angular->y = angles.x;
        angular->z = angles.y;
    }
}
