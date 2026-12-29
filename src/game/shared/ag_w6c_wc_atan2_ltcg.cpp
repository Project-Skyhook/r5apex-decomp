// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine: Combat target-relative angle projection using Atan2Turns (LTCG).
#include "tier0/platform.h"
#include <intrin.h>

extern "C" {
    extern const __m128 g_Sign_141312B70;
    extern const __m128 g_Quarter_141312C50;
    extern const __m128 g_Eighth_1415BD340;
    extern const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
    extern const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
}

static DECOMP_NOINLINE __m128 Atan2Turns_1402FE780(const float* input)
{
    __m128 y = _mm_loadu_ps(input);
    __m128 x = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(y), 0x4e));
    __m128 signY = _mm_and_ps(g_Sign_141312B70, y);
    __m128 sign = _mm_xor_ps(_mm_and_ps(g_Sign_141312B70, x), signY);
    x = _mm_xor_ps(sign, x);
    __m128d t = _mm_cvtps_pd(_mm_div_ps(_mm_sub_ps(y, x), _mm_add_ps(x, y)));
    __m128d t2 = _mm_mul_pd(t, t);
    __m128d t4 = _mm_mul_pd(t2, t2);
    __m128d t8 = _mm_mul_pd(t4, t4);
    __m128d a = _mm_add_pd(_mm_mul_pd(C15_1415BDE20, t2), C13_1415BD6C0);
    __m128d b = _mm_add_pd(_mm_mul_pd(C11_1415BDE90, t2), C9_1415BD890);
    __m128d c = _mm_add_pd(_mm_mul_pd(C7_1415BDEA0, t2), C5_1415BD8A0);
    __m128d d = _mm_add_pd(_mm_mul_pd(C3_1415BDEC0, t2), C1_1415BD8D0);
    __m128d hi = _mm_add_pd(_mm_mul_pd(a, t4), b);
    __m128d lo = _mm_add_pd(_mm_mul_pd(c, t4), d);
    __m128d value = _mm_mul_pd(_mm_add_pd(_mm_mul_pd(hi, t8), lo), t);
    __m128 angle = _mm_sub_ps(_mm_cvtpd_ps(value), g_Eighth_1415BD340);
    return _mm_add_ps(_mm_xor_ps(angle, sign), _mm_xor_ps(g_Quarter_141312C50, signY));
}

static FORCEINLINE float Atan2Rad_w6c(float y, float x)
{
    __m128 v = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return _mm_cvtss_f32(Atan2Turns_1402FE780((const float*)&v)) * 6.2831854820251465f;
}

struct Vec3_fba { float x, y, z; };

// @decomp va=0x140fbaaa0 symbol=ProjectTargetAngles_fbaaa0 status=cleaned name=sub_140fbaaa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ProjectTargetAngles_fbaaa0(
    Vec3_fba* out, const Vec3_fba* target, const Vec3_fba* origin, const Vec3_fba* fwd, const Vec3_fba* right, const Vec3_fba* up, float fovDeg)
{
    float dx = target->x - origin->x;
    float dy = target->y - origin->y;
    float dz = target->z - origin->z;
    float z = dx * fwd->x + dy * fwd->y + dz * fwd->z;
    if (z <= 0.0f)
        return false;
    float halfFov = fovDeg * 0.5f;
    float x = dx * right->x + dy * right->y + dz * right->z;
    float y = -(dx * up->x + dy * up->y + dz * up->z);
    out->x = Atan2Rad_w6c(x, z) / halfFov;
    out->y = Atan2Rad_w6c(y, z) / halfFov;
    out->z = 0.0f;
    return true;
}

extern "C" __declspec(dllexport) bool __keep_ProjectTargetAngles_fbaaa0(
    Vec3_fba* out, const Vec3_fba* target, const Vec3_fba* origin, const Vec3_fba* fwd, const Vec3_fba* right, const Vec3_fba* up, float fovDeg)
{
    return ProjectTargetAngles_fbaaa0(out, target, origin, fwd, right, up, fovDeg);
}
extern "C" __declspec(dllexport) __m128 __keep_Atan2Turns_1402FE780(const float* input)
{
    return Atan2Turns_1402FE780(input);
}
