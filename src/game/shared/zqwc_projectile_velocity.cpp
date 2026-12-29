// Shared weapons: computes projectile velocity with gravity adjustments.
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
        void* pad[159];
        float (*GetGravity)(Projectile*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x308 - 0x234];
    byte moveType;
    byte pad3[0x3dc - 0x309];
    Vector velocity;
    byte pad4[0x168c - 0x3e8];
    float drag;
    byte pad5[0x2388 - 0x1690];
    bool useDrag;
    byte pad6[0x23b0 - 0x2389];
    void* trajectory;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140D00F10(Projectile*);
extern "C" Vector* GetVelocity_140FAB9A0(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x140fab530 symbol=ProjectileVelocity_140FAB530 status=cleaned name=ProjectileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_140FAB530(Projectile* self, Vector* __restrict result, float time, float dt)
{
    if (byte(self->flags >> 12) & 1)
        UpdateVelocity_140D00F10(self);
    new (result) Vector(self->velocity);
    if (self->trajectory)
    {
        Vector tmp;
        *result = *GetVelocity_140FAB9A0(self, &tmp, time, dt);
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
