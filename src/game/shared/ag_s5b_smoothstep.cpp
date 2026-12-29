// @decomp-flags /fp:precise
// Source Engine: Weapon smoothstep ramp curve evaluation (client and server).
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct ClientWeaponCurve
{
    uint8_t pad_0000[0x1420];
    float m_duration; // 0x1420
    float m_endTime;  // 0x1424
};

struct ServerWeaponCurve
{
    uint8_t pad_0000[0x1310];
    float m_duration; // 0x1310
    float m_endTime;  // 0x1314
};

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float FloatMin(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static FORCEINLINE float Clamp(float val, float lo, float hi)
{
    return FloatMin(FloatMax(val, lo), hi);
}

static FORCEINLINE float EvalSmoothstep(float time, float endTime, float duration)
{
    if (duration <= 0.0f)
        return 1.0f;
    float t = Clamp((time - (endTime - duration)) / duration, 0.0f, 1.0f);
    return (t * t) * (3.0f - (2.0f * t));
}
} // namespace

// @decomp va=0x140a5b3c0 symbol=Weapon_EvalSmoothstep_Client_140A5B3C0 status=cleaned name=Weapon_EvalSmoothstep_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_EvalSmoothstep_Client_140A5B3C0(
    const ClientWeaponCurve* self,
    float time)
{
    return EvalSmoothstep(time, self->m_endTime, self->m_duration);
}

// @decomp va=0x14101ef30 symbol=Weapon_EvalSmoothstep_Server_14101EF30 status=cleaned name=Weapon_EvalSmoothstep_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_EvalSmoothstep_Server_14101EF30(
    const ServerWeaponCurve* self,
    float time)
{
    return EvalSmoothstep(time, self->m_endTime, self->m_duration);
}
