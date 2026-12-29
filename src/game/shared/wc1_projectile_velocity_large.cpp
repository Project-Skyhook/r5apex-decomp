// Source Engine game/shared: C_Projectile::ProjectileVelocity implementation.
#include <new>
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
struct Projectile
{
    struct Methods
    {
        void* pad[206];
        float (*GetGravity)(Projectile*);
    }* methods;
    byte pad[0x140 - 8];
    Vector velocity;
    byte pad2[0x452 - 0x14c];
    byte moveType;
    byte pad3[0x1794 - 0x453];
    float drag;
    byte pad4[0x2490 - 0x1798];
    bool useDrag;
    byte pad5[0x24b8 - 0x2491];
    void* trajectory;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140620060(Projectile*);
extern "C" Vector* GetVelocity_1409E5110(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x1409e4bc0 symbol=ProjectileVelocity_1409E4BC0 status=cleaned name=C_Projectile::ProjectileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_1409E4BC0(Projectile* self, Vector* __restrict result, float time, float dt)
{
    UpdateVelocity_140620060(self);
    new (result) Vector(self->velocity);
    if (self->trajectory)
    {
        Vector tmp;
        *result = *GetVelocity_1409E5110(self, &tmp, time, dt);
    }
    if (self->moveType == 5 || self->moveType == 7)
    {
        float drag = self->useDrag ? self->drag : 0.0f;
        Vector velocity = *result;
        Vector delta, displacement;
        ComputeMotion_14084D0C0(velocity, self->methods->GetGravity(self) * g_Gravity_14231ED78->value,
            drag, dt, &delta, &displacement);
        result->x += delta.x;
        result->y += delta.y;
        result->z += delta.z;
    }
    return result;
}
