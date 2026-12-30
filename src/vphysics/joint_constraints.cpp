#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace JointConstraints
{
extern "C" const float g_JointInfinity_14172C0E8;

struct World
{
    byte base[0x30];
    float erp, cfm;
};

struct Joint
{
    World* world;
    byte base[0x70 - 8];
    float erp, cfm;
    byte params[0xa0 - 0x78];
    float anchors[2][4];
};

struct Hinge : Joint
{
    float axes[2][4];
    float orientation[4];
    float velocity, maxForce;
    float lowStop, highStop;
    float fudge, normalCFM, stopERP, stopCFM;
    float bounce;
    int limit;
    float limitError;
};

struct Motor
{
    byte base[0x98];
    // The solver copies these components as raw words.
    u32 linear[3], angular[3];
};

struct RowCount
{
    int rows, unbounded;
};

struct Solver
{
    float fps, erp;
    u32* linear;
    void* reserved;
    u32* angular;
    byte params[0x38 - 0x20];
    float* cfm;
};

extern "C" void SetBallJointRows_140F71F60(Joint*, Solver*, const float*, const float*);
extern "C" void SetSoftBallJointRows_140F722C0(Joint*, Solver*, const float*, const float*);

// @decomp va=0x140f73a60 symbol=InitBallJoint_140F73A60 status=cleaned name=InitBallJoint subsys=particles
extern "C" DECOMP_NOINLINE void InitBallJoint_140F73A60(Joint* self)
{
    memset(self->anchors, 0, sizeof(self->anchors));
}

// @decomp va=0x140f73a80 symbol=CountBallJointRows_140F73A80 status=cleaned name=CountBallJointRows subsys=particles
extern "C" DECOMP_NOINLINE void CountBallJointRows_140F73A80(Joint*, RowCount* count)
{
    count->rows = 3;
    count->unbounded = 3;
}

// @decomp va=0x140f73a90 symbol=BuildSoftBallJoint_140F73A90 status=cleaned name=BuildSoftBallJoint subsys=particles
extern "C" DECOMP_NOINLINE void BuildSoftBallJoint_140F73A90(Joint* self, Solver* solver)
{
    if (self->erp >= 0.0f)
        solver->erp = self->erp;
    if (self->cfm >= 0.0f)
    {
        solver->cfm[0] = self->cfm;
        solver->cfm[1] = self->cfm;
        solver->cfm[2] = self->cfm;
    }
    SetSoftBallJointRows_140F722C0(self, solver, self->anchors[0], self->anchors[1]);
}

// @decomp va=0x140f73af0 symbol=BuildBallJoint_140F73AF0 status=cleaned name=BuildBallJoint subsys=particles
extern "C" DECOMP_NOINLINE void BuildBallJoint_140F73AF0(Joint* self, Solver* solver)
{
    SetBallJointRows_140F71F60(self, solver, self->anchors[0], self->anchors[1]);
}

// @decomp va=0x140f73b10 symbol=InitHingeJoint_140F73B10 status=cleaned name=InitHingeJoint subsys=particles
extern "C" DECOMP_NOINLINE void InitHingeJoint_140F73B10(Hinge* self)
{
    const float limit = g_JointInfinity_14172C0E8;
    memset(self->anchors, 0, sizeof(self->anchors));
    memset(self->axes[0], 0, sizeof(self->axes[0]));
    self->axes[0][0] = 1.0f;
    memset(self->axes[1], 0, sizeof(self->axes[1]));
    self->axes[1][0] = 1.0f;
    memset(self->orientation, 0, sizeof(self->orientation));
    World* world = self->world;
    self->lowStop = -limit;
    self->highStop = limit;
    self->velocity = self->maxForce = 0.0f;
    self->fudge = 1.0f;
    self->normalCFM = world->cfm;
    self->stopERP = world->erp;
    self->stopCFM = world->cfm;
    self->bounce = 0.0f;
    self->limit = 0;
    self->limitError = 0.0f;
}

// @decomp va=0x140f779d0 symbol=InitMotorJoint_140F779D0 status=cleaned name=InitMotorJoint subsys=particles
extern "C" DECOMP_NOINLINE void InitMotorJoint_140F779D0(Motor* self)
{
    memset(self->linear, 0, sizeof(self->linear));
    memset(self->angular, 0, sizeof(self->angular));
}

// @decomp va=0x140f77a00 symbol=SetMotorRows_140F77A00 status=cleaned name=SetMotorRows subsys=particles
extern "C" DECOMP_NOINLINE void SetMotorRows_140F77A00(Motor* self, Solver* solver)
{
    const u32 x = self->linear[0];
    _ReadBarrier();
    u32* linear = solver->linear;
    u32* angular = reinterpret_cast<u32*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(solver->angular))));
    linear[0] = x;
    linear[1] = self->linear[1];
    linear[2] = self->linear[2];
    angular[0] = self->angular[0];
    angular[1] = self->angular[1];
    angular[2] = self->angular[2];
}
} // namespace JointConstraints
