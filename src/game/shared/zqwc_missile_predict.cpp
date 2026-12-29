// Weapons and combat: predicts server CMissile velocity over a future time delta.
#include "tier0/platform.h"
#include <intrin.h>

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140D00F10(byte*);
extern "C" __declspec(noalias) void SetVelocity_140D01D90(byte*, const Vector&);
extern "C" __declspec(noalias) Vector* GetMissileVelocity_140FCAEC0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetGuidedVelocity_140FCB0D0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetFlightVelocity_140FC9270(byte*, Vector*, float);
extern "C" __declspec(noalias) Vector* GetProjectileVelocity_140FAB9A0(byte*, Vector*, float, float);
extern "C" byte* g_Gravity_14231ED78;

static FORCEINLINE Vector Velocity(byte* self)
{
    if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        UpdateVelocity_140D00F10(self);
    return *reinterpret_cast<Vector*>(self + 0x3dc);
}

// @decomp va=0x140fc99e0 symbol=PredictMissileVelocity_140FC99E0 status=cleaned name=CMissile::vfunc_310 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* PredictMissileVelocity_140FC99E0(byte* self, Vector* result, float time, float delta)
{
    Vector saved, tmp[2];
    Vector& temp = tmp[0];
    Vector& other = tmp[1];
    if (*reinterpret_cast<void**>(self + 0x23b0))
    {
        saved = Velocity(self);
        SetVelocity_140D01D90(self, *GetFlightVelocity_140FC9270(self, &temp, delta));
        {
            Vector* __restrict v = GetProjectileVelocity_140FAB9A0(self, &temp, time, delta);
            result->x = v->x;
            float y = v->y, z = v->z;
            result->y = y;
            result->z = z;
        }
        SetVelocity_140D01D90(self, saved);
    }
    else if (self[0x24f0])
    {
        saved = Velocity(self);
        SetVelocity_140D01D90(self, *GetFlightVelocity_140FC9270(self, &temp, delta));
        time -= *reinterpret_cast<float*>(self + 0x23c8);
        const Vector& v = self[0x24f1] ? *GetGuidedVelocity_140FCB0D0(self, &temp, time, delta)
                               : *GetMissileVelocity_140FCAEC0(self, &other, time, delta);
        float x = v.x, y = _mm_cvtss_f32(_mm_set_ss(v.y)), z = v.z;
        volatile Vector* out = result;
        out->x = x;
        out->y = y;
        out->z = z;
        SetVelocity_140D01D90(self, saved);
    }
    else
    {
        Vector* __restrict v = GetFlightVelocity_140FC9270(self, &other, delta);
        result->x = v->x;
        float y = v->y, z = v->z;
        result->y = y;
        result->z = z;
    }
    if (self[0x308] == 5 || self[0x308] == 7)
    {
        using Gravity = float (*)(byte*);
        float gravity = (*reinterpret_cast<Gravity**>(self))[0x4f8 / 8](self);
        float z = result->z;
        _ReadWriteBarrier();
        result->z = z - gravity * *reinterpret_cast<float*>(g_Gravity_14231ED78 + 0x68) * delta;
    }
    return result;
}
