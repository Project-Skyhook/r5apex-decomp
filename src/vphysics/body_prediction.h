#pragma once
#include "mathlib/vector.h"
#include "mathlib/quaternion_derivative.h"

namespace PhysicsPrediction
{
struct Geometry
{
    u8 pad[0x38];
    u32 flags;
    u8 gap[0x80 - 0x3c];
    Vector* origin;
};
struct Body
{
    u8 pad[0x90];
    Vector origin;
    u8 gap[0xd0 - 0x9c];
    Geometry** geometries;
    int count;
    u8 reserved[0x180 - 0xdc];
    float orientation[4];
    u8 state[0x20];
    Vector velocity;
    float pad1bc;
    float angularVelocity[4];
};

static DECOMP_NOINLINE void dDQfromW_140F79AD0(const float* w, const float* q, float* __restrict dq)
{
    QuaternionDerivative(w, q, dq);
}

static FORCEINLINE void PredictBodyTransform(Body* body, float dt, Vector* position, Vector4D* rotation)
{
    if (position)
    {
        const Geometry* geom = body->count ? body->geometries[0] : nullptr;
        const Vector* start = geom && (geom->flags & 4) ? geom->origin : &body->origin;
        float x = dt * body->velocity.x + start->x;
        float z = dt * body->velocity.z + start->z;
        float y = dt * body->velocity.y + start->y;
        position->z = z;
        position->y = y;
        position->x = x;
    }
    if (rotation)
    {
        float dq[4];
        const auto* q = body->orientation;
        dDQfromW_140F79AD0(body->angularVelocity, q, dq);
        float dw = dq[0] * dt + q[0];
        float dx = dq[1] * dt + q[1];
        float dy = dq[2] * dt + q[2];
        float dz = dq[3] * dt + q[3];
        rotation->z = dz;
        rotation->w = dw;
        rotation->x = dx;
        rotation->y = dy;
    }
}
}
