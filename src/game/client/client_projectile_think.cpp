// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

namespace
{
struct Vec { float x, y, z; };
struct Projectile
{
    struct Methods
    {
        void* pad[8];
        const Vec& (*Origin)(Projectile*);
        void* more[157];
        bool (*KeepAngles)(Projectile*);
    }* methods;
    byte pad[0x24b8 - 8];
    void* velocity;
    void* position;
    byte pad2[0x2504 - 0x24c8];
    bool active;
};
struct Globals
{
    byte pad[16];
    float time;
    byte pad2[28];
    float dt;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" Vec* Velocity_1409E5110(Projectile*, Vec*, float, float);
extern "C" Vec* Position_1409E5330(Projectile*, Vec*, float);
extern "C" void SetVelocity_14061EF30(Projectile*, const Vec&);
extern "C" void VectorAngles_42c5d0(const Vec&, Vec&);
extern "C" void SetAngles_14061ECA0(Projectile*, const Vec&);
extern "C" void FadeEnt_SetTick_1407D7290(Projectile*, float, const char*);

static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
}

// @decomp va=0x1409e54a0 size=395 symbol=ProjectileThink_1409E54A0 status=cleaned name=sub_1409e54a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileThink_1409E54A0(Projectile* self)
{
    float dt = g_Globals_14171F448->dt;
    if (self->active && dt > 0.f)
    {
        float vx, vy, vz;
        Vec result;
        if (self->velocity)
        {
            Vec temp;
            Vec* v = Velocity_1409E5110(self, &temp, g_Globals_14171F448->time, dt);
            float x0 = v->x;
            float y0 = v->y;
            float z0 = v->z;
            _ReadBarrier();
            vy = y0;
            vx = x0;
            vz = z0;
        }
        else if (self->position)
        {
            Vec& next = result;
            Position_1409E5330(self, &next, g_Globals_14171F448->time);
            const Vec& pos = self->methods->Origin(self);
            _ReadBarrier();
            float scale = 1.f / dt;
            vx = (next.x - pos.x) * scale;
            vy = (next.y - pos.y) * scale;
            vz = (next.z - pos.z) * scale;
        }
        else
            return;
        result.z = vz;
        result.y = vy;
        result.x = vx;
        SetVelocity_14061EF30(self, result);
        if (!self->methods->KeepAngles(self))
        {
            float x = float(fabs(double(vx)));
            float y = float(fabs(double(vy)));
            float z = float(fabs(double(vz)));
            if (!(Max(Max(x, y), z) <= 0.01f))
            {
                Vec angles;
                VectorAngles_42c5d0(result, angles);
                SetAngles_14061ECA0((Projectile*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), angles);
            }
        }
    }

    FadeEnt_SetTick_1407D7290(self, g_Globals_14171F448->time, "PST");
}
