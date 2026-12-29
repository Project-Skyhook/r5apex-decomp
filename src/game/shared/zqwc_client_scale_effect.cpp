// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientWeaponEffect
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


struct Vector
{
    float x,y,z;
    FORCEINLINE void Scale(float factor)
    {
        x = factor*x;
        y = factor*y;
        z = factor*z;
    }
};
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" void Base_1405F0D90(Weapon*, Vector*);
extern "C" float Charge_140A50AA0(byte*);
extern "C" float EffectScale_140A60C70(byte*);
extern "C" float Fov_140861560(byte*);
extern "C" Weapon* Active_1407D0870(byte*);
extern "C" float ZoomFov_140A5B2C0(Weapon*);
extern "C" float Factor_140860F40();
extern "C" float Floor_141201848(float);

static FORCEINLINE byte* Local()
{
    unsigned handle = g_Player_14172E9CC.value;
    if (handle == ~0u)
        return nullptr;
    unsigned serial = g_Player_14172E9CC.serial;
    const auto& entry = *(Entry*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)&g_ClientEntries_141F33F58[int(handle & 65535)]));
    return entry.serial == serial ? entry.entity : nullptr;
}

static FORCEINLINE float CosineEase(float fraction)
{
    __m128 scaled = _mm_set1_ps(fraction * 3.1415927410125732f);
    __m128 angle = _mm_add_ps(scaled, _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), angle));
    __m128 quadrantFloat = _mm_cvtepi32_ps(quadrant);
    __m128i parity = _mm_and_si128(_mm_set1_epi32(1), quadrant);
    __m128i sign = _mm_and_si128(_mm_set1_epi32(2), quadrant);
    __m128 selectSine = _mm_castsi128_ps(_mm_cmpeq_epi32(parity, _mm_setzero_si128()));
    sign = _mm_slli_epi32(sign, 30);

    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(1.57080078125f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-6f), quadrantFloat));
    angle = _mm_sub_ps(angle, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), quadrantFloat));
    __m128 square = _mm_mul_ps(angle, angle);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-5f), square);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, square), _mm_set1_ps(1.0f));
    cosine = _mm_andnot_ps(selectSine, cosine);

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), square);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, square), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(square, angle)), angle);
    sine = _mm_and_ps(sine, selectSine);

    __m128 value = _mm_xor_ps(_mm_or_ps(cosine, sine), _mm_castsi128_ps(sign));
    return (1.0f - _mm_cvtss_f32(value)) * 0.5f;
}

// @decomp va=0x140a5e5e0 symbol=ScaleWeaponEffect_140A5E5E0 status=cleaned name=ScaleWeaponEffect subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScaleWeaponEffect_140A5E5E0(Weapon* self, Vector* v)
{
    Base_1405F0D90(self,v);
    if (self->Field<Weapon*>(0x16a8)->Field<bool>(0x27f))
        v->Scale(CosineEase(Charge_140A50AA0(reinterpret_cast<byte*>(self)-16)));
    if (self->Field<Weapon*>(0x16a8)->Field<bool>(0x280))
        v->Scale(EffectScale_140A60C70(reinterpret_cast<byte*>(self)-16));
    if (self->Field<Weapon*>(0x16a8)->Field<float>(0x294) == 0.0f)
        return;

    using Check = bool(*)(byte*);
    using Get = byte*(*)(byte*);
    byte* owner = Resolve(self->Field<unsigned>(0x42c));
    if (!owner || !(*reinterpret_cast<Check**>(owner))[0x4b8 / 8](owner))
        return;
    byte* player = (*reinterpret_cast<Get**>(owner))[0x550 / 8](owner);
    if (Local() != player)
        return;
    float fov = Fov_140861560(player);
    Weapon* weapon = Active_1407D0870(player);
    float zoom = weapon && Resolve(weapon->Field<unsigned>(0x1300)) ? ZoomFov_140A5B2C0(weapon) : 40.0f;
    int rounded = int(Floor_141201848(Factor_140860F40()*zoom + 0.5f));
    float scale = float(fabs(double((fov - rounded) / self->Field<Weapon*>(0x16a8)->Field<float>(0x294))));
    v->Scale(_mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(scale),_mm_setzero_ps()),_mm_set_ss(1.0f))));
}
}



