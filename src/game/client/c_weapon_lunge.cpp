// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/shared/weapon_curve.h"
#include "game/client/entity_handle_lookup.h"
#include <cstring>
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

extern "C" void UpdateVelocity_140620060(byte*);

static FORCEINLINE byte* FindOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}
}

extern "C" byte* g_SpeedScale_142343138;
extern "C" void AngleVectors_14042C150(const Vector*, Vector*);

// @decomp va=0x140a5ae80 size=394 symbol=GetLungeRange_140A5AE80 status=cleaned name=GetLungeRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float GetLungeRange_140A5AE80(byte* self)
{
    const float multiplier = Field<float>(g_SpeedScale_142343138, 0x68);
    if (multiplier > 1.f)
    {
        float speed = 0.f;
        byte* owner = FindOwner(static_cast<const volatile u32&>(Field<u32>(self, 0x43c)));
        if (owner)
        {
            UpdateVelocity_140620060(owner);
            Vector velocity;
            std::memcpy(&velocity, owner + 0x140, sizeof(velocity));
            Vector forward, angles;
            using GetAngles = const Vector* (*)(byte*, Vector*);
            AngleVectors_14042C150((*reinterpret_cast<GetAngles**>(owner))[0x648 / 8](owner, &angles), &forward);
            float dot = forward.x * velocity.x;
            dot += forward.y * velocity.y;
            dot += forward.z * velocity.z;
            const float x = forward.x * dot;
            const float y = forward.y * dot;
            const float z = forward.z * dot;
            const float planarSquared = y * y + x * x;
            const float planar = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(planarSquared)));
            speed = WeaponCurve::FloatMax(WeaponCurve::FloatMax(0.f, -z), planar);
        }
        const float base = Field<float>(self, 0x1a98);
        return WeaponCurve::FloatMin(WeaponCurve::FloatMax(speed * Field<float>(self, 0x1a94), base), base * multiplier);
    }
    return Field<float>(self, 0x1a98);
}
