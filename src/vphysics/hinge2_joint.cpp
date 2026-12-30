// @decomp-flags /fp:precise
#include "vphysics/joint_limit_motor.h"

namespace
{
struct Hinge2
{
    byte base[0x110];
    dxJointLimitMotor axisA;
    dxJointLimitMotor axisB;
};

struct ConstraintResult
{
    int count;
    int unbounded;
};

extern "C" float Hinge2_GetAngle_140F74A90(Hinge2*);
}

// @decomp va=0x140f74d70 symbol=Hinge2_GetInfo1_140F74D70 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void Hinge2_GetInfo1_140F74D70(Hinge2* self, ConstraintResult* out)
{
    constexpr float pi = 3.14159265358979323846f;
    out->count = 4;
    out->unbounded = 4;
    float lo = self->axisA.m_flLoStop;
    if ((lo >= -pi || self->axisA.m_flHiStop <= pi) && self->axisA.m_flHiStop >= lo)
    {
        const float angle = Hinge2_GetAngle_140F74A90(self);
        if (dxJointLimitMotor_testRotationalLimit(&self->axisA, angle))
            goto powered;
    }
    if (self->axisA.m_flMaxForce > 0.0f)
    {
    powered:
        ++out->count;
    }
    self->axisB.m_nLimit = 0;
    if (self->axisB.m_flMaxForce > 0.0f)
        ++out->count;
}
