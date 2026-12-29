// Weapons and combat: predicts client missile velocity over a future time delta.
#include "tier0/platform.h"
#include <intrin.h>

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140620060(byte*);
extern "C" __declspec(noalias) void SetVelocity_14061EF30(byte*, const Vector&);
extern "C" __declspec(noalias) Vector* GetMissileVelocity_140A073C0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetGuidedVelocity_140A07580(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetFlightVelocity_140A055D0(byte*, Vector*, float);
extern "C" __declspec(noalias) Vector* GetProjectileVelocity_1409E5110(byte*, Vector*, float, float);
extern "C" byte* g_Gravity_14231ED78;

static FORCEINLINE Vector Velocity(byte* self)
{
    UpdateVelocity_140620060(self);
    return *reinterpret_cast<Vector*>(self + 0x140);
}

// @decomp va=0x140a05d20 symbol=PredictMissileVelocity_140A05D20 status=cleaned name=PredictMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* PredictMissileVelocity_140A05D20(byte* self, Vector* result, float time, float delta)
{
    Vector saved, tmp[2];
    Vector& temp = tmp[0];
    Vector& other = tmp[1];
    if (*reinterpret_cast<void**>(self + 0x24b8))
    {
        saved = Velocity(self);
        SetVelocity_14061EF30(self, *GetFlightVelocity_140A055D0(self, &temp, delta));
        {
            Vector* __restrict v = GetProjectileVelocity_1409E5110(self, &temp, time, delta);
            result->x = v->x;
            float y = v->y, z = v->z;
            result->y = y;
            result->z = z;
        }
        SetVelocity_14061EF30(self, saved);
    }
    else if (self[0x288c])
    {
        saved = Velocity(self);
        SetVelocity_14061EF30(self, *GetFlightVelocity_140A055D0(self, &temp, delta));
        time -= *reinterpret_cast<float*>(self + 0x24d0);
        const Vector& v = self[0x288d] ? *GetGuidedVelocity_140A07580(self, &temp, time, delta)
                               : *GetMissileVelocity_140A073C0(self, &other, time, delta);
        float x = v.x, y = _mm_cvtss_f32(_mm_set_ss(v.y)), z = v.z;
        volatile Vector* out = result;
        out->x = x;
        out->y = y;
        out->z = z;
        SetVelocity_14061EF30(self, saved);
    }
    else
    {
        Vector* __restrict v = GetFlightVelocity_140A055D0(self, &other, delta);
        result->x = v->x;
        float y = v->y, z = v->z;
        result->y = y;
        result->z = z;
    }
    if (self[0x452] == 5 || self[0x452] == 7)
    {
        using Gravity = float (*)(byte*);
        float gravity = (*reinterpret_cast<Gravity**>(self))[0x670 / 8](self);
        float z = result->z;
        _ReadWriteBarrier();
        result->z = z - gravity * *reinterpret_cast<float*>(g_Gravity_14231ED78 + 0x68) * delta;
    }
    return result;
}

