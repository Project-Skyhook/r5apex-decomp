// Client UI: computes listener basis vectors and updates Miles 3D audio listener state.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
struct Vector { float x, y, z; };
namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE void SinCos(__m128 x, __m128& sine, __m128& cosine)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    __m128 signC = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, _mm_add_epi32(quadrant, LowBit_1415BCD60)), 30));
    cosine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(c, even), _mm_andnot_ps(even, s)), signC);
    sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}


static DECOMP_NOINLINE void AngleVectors_14042C3A0(const Vector* a, Vector* forward, Vector* right, Vector* up)
{
    __m128 s, c;
    SinCos(_mm_mul_ps(_mm_set_ps(0.f, a->z, a->y, a->x), _mm_set1_ps(0.0174532925f)), s, c);
    float sp = s.m128_f32[0], sy = s.m128_f32[1], sr = s.m128_f32[2];
    float cp = c.m128_f32[0], cy = c.m128_f32[1], cr = c.m128_f32[2];
    if (forward)
        *forward = {cp*cy, cp*sy, -sp};
    if (right)
        *right = {cr*sy - sr*sp*cy, -cr*cy - sr*sp*sy, -sr*cp};
    if (up)
        *up = {cr*sp*cy + sr*sy, cr*sp*sy - sr*cy, cr*cp};
}

struct ListenerConfig { byte reserved[0x6c]; int disabled; };
struct Listener { Vector position, forward, up; };
extern "C" ListenerConfig* g_ListenerConfig_142334AA8;
extern "C" Listener g_Listener_1655B9BB0;
extern "C" void* g_Miles_1655B96F8;
extern "C" __declspec(dllimport) void MilesQueueListener3DPosition(void*, int, float, float, float);
extern "C" __declspec(dllimport) void MilesQueueListener3DOrientation(void*, int, float, float, float, float, float, float);

// @decomp va=0x140956720 symbol=UpdateListener_140956720 status=cleaned name=UpdateListener subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void UpdateListener_140956720(const Vector* position, const Vector* angles)
{
    int disabled = g_ListenerConfig_142334AA8->disabled;
    if (disabled)
        return;
    Vector forward, up;
    AngleVectors_14042C3A0(angles, &forward, reinterpret_cast<Vector*>(static_cast<uintptr_t>(disabled)), &up);
    Listener& listener = g_Listener_1655B9BB0;
    listener.position.x = position->x;
    listener.position.y = position->y;
    listener.position.z = position->z;
    listener.forward.x = forward.x;
    listener.forward.y = forward.y;
    listener.forward.z = forward.z;
    listener.up.x = up.x;
    listener.up.y = up.y;
    listener.up.z = up.z;
    MilesQueueListener3DPosition(g_Miles_1655B96F8, 0, listener.position.x, listener.position.y, listener.position.z);
    MilesQueueListener3DOrientation(g_Miles_1655B96F8, 0, listener.forward.x, listener.forward.y,
        listener.forward.z, listener.up.x, listener.up.y, listener.up.z);
}
