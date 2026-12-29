// @decomp-ltcg
// Source Engine server: CProjectile::ProjectileVelocity implementation.
#include <new>
#include <intrin.h>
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
    byte pad4[0x450 - 0x3e8];
    Vector origin;
    byte pad5[0x594 - 0x45c];
    int index;
    byte pad6[0x168c - 0x598];
    float drag;
    byte pad7[0x2388 - 0x1690];
    bool useDrag;
    byte pad8[0x23b0 - 0x2389];
    void* trajectory;
    byte pad9[0x24c4 - 0x23b8];
    bool checkSurface;
};
struct Gravity
{
    byte reserved[0x68];
    float value;
};
extern "C" void CalcAbsPosition_140D00790(Projectile*);
static DECOMP_NOINLINE void* FindSurface_140B67C50(Projectile*, const Vector* origin, int index)
{
    return index != -1 ? const_cast<Vector*>(origin) : nullptr;
}
extern "C" __declspec(dllexport) void* KeepFindSurface(Projectile* self, const Vector* origin, int index)
{
    return FindSurface_140B67C50(self, origin, index);
}
extern "C" void SurfaceVelocity_140B67F80(Projectile*, Vector*, void*, float);
extern "C" Gravity* g_Gravity_14231ED78;
extern "C" void UpdateVelocity_140D00F10(Projectile*);
extern "C" Vector* GetVelocity_140FAB9A0(Projectile*, Vector*, float, float);
extern "C" void ComputeMotion_14084D0C0(const Vector&, float, float, float, Vector*, Vector*);
}

// @decomp va=0x140b681b0 symbol=ProjectileVelocity_140B681B0 status=cleaned name=CProjectile::ProjectileVelocity subsys=particles
extern "C" DECOMP_NOINLINE Vector* ProjectileVelocity_140B681B0(Projectile* self, Vector* result, float time, float dt)
{
    if (self->checkSurface)
    {
        int index = self->index;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 11)) & 1)
            CalcAbsPosition_140D00790(self);
        if (void* surface = FindSurface_140B67C50(self, &self->origin, index))
        {
            SurfaceVelocity_140B67F80(self, result, surface, dt);
            return result;
        }
    }
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(self->flags >> 12)) & 1)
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
