// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
extern "C" double fabs(double);
extern "C" byte* g_WeaponGlobals_14D4EC368;
extern "C" Vec3* Velocity_140FAB9A0(byte*, Vec3*, float, float);
extern "C" Vec3* Position_140FABBE0(byte*, Vec3*, float);
extern "C" Vec3* Origin_140B38600(byte*);
extern "C" void SetVelocity_140D01D90(byte*, const Vec3&);
extern "C" void Angles_14042C5D0(const Vec3&, Vec3*);
extern "C" void SetAngles_140D018F0(byte*, const Vec3&);
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);

static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// @decomp va=0x140fabd80 symbol=ProjectileThink_140FABD80 status=cleaned name=ProjectileThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileThink_140FABD80(byte* self)
{
    float dt = Field<float>(g_WeaponGlobals_14D4EC368, 0x30);
    if (self[0x2400] && dt > 0.f)
    {
        Vec3 velocity;
        Vec3 result;
        if (Field<void*>(self, 0x23b0))
        {
            Vec3 temp;
            Vec3* v = Velocity_140FAB9A0(self, &temp, Field<float>(g_WeaponGlobals_14D4EC368, 0x10), dt);
            velocity.x = v->x;
            velocity.y = v->y;
            velocity.z = v->z;
        }
        else if (Field<void*>(self, 0x23b8))
        {
            Vec3& next = result;
            Position_140FABBE0(self, &next, Field<float>(g_WeaponGlobals_14D4EC368, 0x10));
            Vec3& pos = *Origin_140B38600(self);
            float scale = 1.f / dt;
            velocity.x = (next.x - pos.x) * scale;
            velocity.y = (next.y - pos.y) * scale;
            velocity.z = (next.z - pos.z) * scale;
        }
        else
            return;
        result.z = velocity.z;
        result.y = velocity.y;
        result.x = velocity.x;
        SetVelocity_140D01D90(self, result);
        if (!Field<bool(**)(byte*)>(self, 0)[0x378/8](self))
        {
            float x = float(fabs(double(velocity.x)));
            float y = float(fabs(double(velocity.y)));
            float z = float(fabs(double(velocity.z)));
            if (!(Max(Max(x, y), z) <= 0.01f))
            {
                Vec3 angles;
                Angles_14042C5D0(result, &angles);
                SetAngles_140D018F0((byte*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), angles);
            }
        }
    }

    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
    int tick = time == -1.f ? -1 : int(time / Field<float>(g_WeaponGlobals_14D4EC368, 0x44) + 0.5f);
    int index = FindThink_140B5CCB0(self, "PST");
    if (index == -1)
        index = RegisterThink_140B5CD50(self, "PST");
    int& next = Field<int>(Field<byte*>(self, 0x98), 32 * size_t(index) + 0x18);
    if (next != tick)
        next = tick;
    SetThinkActive_140B5D0B0(self, tick != -1);
}


