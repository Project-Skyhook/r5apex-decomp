// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/shared/weapon_curve.h"
#include "game/server/entity_handle_cast.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

extern "C" void UpdateVelocity_140D00F10(byte*);

static FORCEINLINE Vector Velocity(byte* entity)
{
    if (byte(Field<u32>(entity, 0x230) >> 12) & 1)
        UpdateVelocity_140D00F10(entity);
    return Field<Vector>(entity, 0x3dc);
}
}

extern "C" byte* g_SpeedScale_142343138;
extern "C" void AngleVectors_14042C150(const Vector*, Vector*);

// @decomp va=0x14101e740 size=410 symbol=GetLungeRange_14101E740 status=cleaned name=GetLungeRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetLungeRange_14101E740(byte* self)
{
    const float multiplier = Field<float>(g_SpeedScale_142343138, 0x68);
    if (multiplier > 1.f)
    {
        float speed = 0.f;
        byte* owner = ServerHandles::ResolveByIndex<byte>(Field<u32>(self, 0x3a0));
        if (owner)
        {
            const Vector velocity = Velocity(owner);
            Vector forward, angles;
            using GetAngles = const Vector* (*)(byte*, Vector*);
            AngleVectors_14042C150((*reinterpret_cast<GetAngles**>(owner))[0x4b8 / 8](owner, &angles), &forward);
            float dot = velocity.x * forward.x;
            dot += velocity.y * forward.y;
            dot += velocity.z * forward.z;
            const float x = forward.x * dot;
            const float y = forward.y * dot;
            const float z = forward.z * dot;
            const float planarSquared = x * x + y * y;
            const float planar = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(planarSquared)));
            speed = WeaponCurve::FloatMax(WeaponCurve::FloatMax(0.f, -z), planar);
        }
        const float base = Field<float>(self, 0x1a08);
        return WeaponCurve::FloatMin(WeaponCurve::FloatMax(speed * Field<float>(self, 0x1a04), base), base * multiplier);
    }
    return Field<float>(self, 0x1a08);
}
