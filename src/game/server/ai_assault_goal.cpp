// @decomp-flags /Os
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct GoalDescription
{
    byte base[0x18];
    Vector position;
    float radius;
};
struct BaseBehavior
{
    struct Methods
    {
        void* slots[2];
        void (*DescribeGoal)(BaseBehavior*, GoalDescription*);
    }* methods;
};
struct AssaultBehavior
{
    byte base[0x40];
    BaseBehavior* implementation;
    byte pad[0xa0 - 0x48];
    float defaultRadius, destinationRadius;
    byte state[10];
    bool atDestination, hasGoal;
};
}
extern "C" const Vector& AssaultPosition_140EE0210(AssaultBehavior*);

// @decomp va=0x140ee0d70 symbol=DescribeAssaultGoal status=cleaned name=CAI_AssaultBehavior::DescribeGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DescribeAssaultGoal(AssaultBehavior* self, GoalDescription* goal)
{
    self->implementation->methods->DescribeGoal(self->implementation, goal);
    if (self->hasGoal)
    {
        const Vector& position = AssaultPosition_140EE0210(self);
        goal->position.x = position.x;
        goal->position.y = position.y;
        goal->position.z = position.z;
        const float radius = self->atDestination ? self->destinationRadius : self->defaultRadius;
        goal->radius = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(radius), _mm_set_ss(4.0f)));
    }
}
