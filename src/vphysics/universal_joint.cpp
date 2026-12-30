// @decomp-flags /fp:precise
#include "vphysics/joint_limit_motor.h"

namespace
{
struct UniversalJoint
{
    byte base[0x100];
    dxJointLimitMotor axisA;
    dxJointLimitMotor axisB;
};

struct ConstraintResult
{
    int count;
    int unbounded;
};

extern "C" float Joint_GetAngleA_140F753D0(UniversalJoint*);
extern "C" float Joint_GetAngleB_140F755D0(UniversalJoint*);
}

// @decomp va=0x140f757f0 symbol=UniversalJoint_GetInfo1_140F757F0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void UniversalJoint_GetInfo1_140F757F0(UniversalJoint* self, ConstraintResult* out)
{
    constexpr float pi = 3.14159265358979323846f;
    out->unbounded = 4;
    out->count = 4;

    bool limA = self->axisA.m_flMaxForce > 0.0f;
    bool limB = self->axisB.m_flMaxForce > 0.0f;
    const bool needA = (self->axisA.m_flLoStop >= -pi || self->axisA.m_flHiStop <= pi)
        && self->axisA.m_flHiStop >= self->axisA.m_flLoStop;
    const bool needB = (self->axisB.m_flLoStop >= -pi || self->axisB.m_flHiStop <= pi)
        && self->axisB.m_flHiStop >= self->axisB.m_flLoStop;
    if (needA || needB)
    {
        float angA = Joint_GetAngleA_140F753D0(self);
        float angB = Joint_GetAngleB_140F755D0(self);
        if (needA && dxJointLimitMotor_testRotationalLimit(&self->axisA, angA))
            limA = true;
        if (needB && dxJointLimitMotor_testRotationalLimit(&self->axisB, angB))
            limB = true;
    }
    if (limA)
        ++out->count;
    if (limB)
        ++out->count;
}
