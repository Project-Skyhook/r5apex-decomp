// @decomp-ltcg
// @decomp-flags /fp:precise
#include "vphysics/body_prediction.h"
#include "mathlib/quaternion_matrix.h"

using PhysicsPrediction::Body;

static DECOMP_NOINLINE void PredictBodyTransform_140A88750(Body* body, float dt, Vector* position, Vector4D* rotation)
{
    PhysicsPrediction::PredictBodyTransform(body, dt, position, rotation);
}

static DECOMP_NOINLINE void QuaternionMatrix_14042E410(const Vector4D* q, matrix3x4_t* matrix)
{
    QuaternionMatrix(q, matrix);
}

namespace
{
struct PhysicsObject
{
    void* methods;
    Body* body;
};
struct SimulationTime
{
    float current;
    float previous;
    u8 pad[8];
    float offset;
};
extern "C" SimulationTime g_SimTime_165DB1CA0;
extern "C" SimulationTime g_ClientSimTime_165710400;
extern "C" void MatrixAngles_14042AAA0(const matrix3x4_t* matrix, Vector* angles);

static FORCEINLINE void GetPosition(const SimulationTime& time, PhysicsObject* self, Vector* position, Vector* angles)
{
    Vector4D q;
    float dt = time.current - time.previous + time.offset;
    PredictBodyTransform_140A88750(self->body, dt, position, angles ? &q : nullptr);
    if (angles)
    {
        matrix3x4_t matrix;
        QuaternionMatrix_14042E410(&q, &matrix);
        MatrixAngles_14042AAA0(&matrix, angles);
    }
}
}

// @decomp va=0x140f51900 symbol=GetPredictedPosition_140F51900 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE int GetPredictedPosition_140F51900(PhysicsObject* self, Vector* position, Vector* angles)
{
    GetPosition(g_SimTime_165DB1CA0, self, position, angles);
    return 1;
}

// @decomp va=0x140f51970 symbol=ReadPredictedPosition_140F51970 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void ReadPredictedPosition_140F51970(PhysicsObject* self, Vector* position, Vector* angles)
{
    GetPosition(g_SimTime_165DB1CA0, self, position, angles);
}

// @decomp va=0x140a6f0c0 symbol=GetPredictedPosition_140A6F0C0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetPredictedPosition_140A6F0C0(PhysicsObject* self, Vector* position, Vector* angles)
{
    GetPosition(g_ClientSimTime_165710400, self, position, angles);
    return 1;
}

// @decomp va=0x140a6f1b0 symbol=ReadPredictedPosition_140A6F1B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReadPredictedPosition_140A6F1B0(PhysicsObject* self, Vector* position, Vector* angles)
{
    GetPosition(g_ClientSimTime_165710400, self, position, angles);
}
