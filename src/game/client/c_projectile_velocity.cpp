// @decomp-ltcg
#include "mathlib/vector.h"

namespace
{
struct Projectile
{
    struct Methods
    {
        void* pad[206];
        float (*GetGravity)(Projectile*);
    }* methods;
    byte pad08[0x140 - 8];
    Vector velocity;
    Vector origin;
    byte pad158[0x3f0 - 0x158];
    int index;
    byte pad3F4[0x452 - 0x3f4];
    byte moveType;
    byte pad453[0x1794 - 0x453];
    float drag;
    byte pad1798[0x2490 - 0x1798];
    bool useDrag;
    byte pad2491[0x24b8 - 0x2491];
    void* trajectory;
    byte pad24C0[0x2824 - 0x24c0];
    bool checkSurface;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" void CalcAbsPosition_14061F810(Projectile*);
extern "C" void* LookupSurface(const Vector*, int);
static DECOMP_NOINLINE void* FindSurface_1407E1160(Projectile*, const Vector* origin, int index)
{
    return LookupSurface(origin, index);
}
extern "C" __declspec(dllexport) void* Client_FindSurface(Projectile* self, const Vector* origin, int index)
{
    return FindSurface_1407E1160(self, origin, index);
}
extern "C" void SurfaceVelocity_1407E14B0(Projectile*, Vector*, void*, float);
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140620060(Projectile*);
extern "C" Vector* GetVelocity_1409E5110(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x1407e1690 symbol=ProjectileVelocity_1407E1690 status=cleaned name=CProjectile::ProjectileVelocity subsys=animation
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_1407E1690(Projectile* self, Vector* result, float time, float dt)
{
    if (self->checkSurface)
    {
        int index = self->index;
        CalcAbsPosition_14061F810(self);
        if (void* surface = FindSurface_1407E1160(self, &self->origin, index))
        {
            SurfaceVelocity_1407E14B0(self, result, surface, dt);
            return result;
        }
    }
    UpdateVelocity_140620060(self);
    *result = self->velocity;
    if (self->trajectory)
    {
        Vector tmp;
        const Vector* value = GetVelocity_1409E5110(self, &tmp, time, dt);
        result->x = value->x;
        result->y = value->y;
        result->z = value->z;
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
