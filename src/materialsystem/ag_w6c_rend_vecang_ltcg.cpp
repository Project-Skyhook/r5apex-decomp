// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine: Rendering VectorAngles using Atan2Turns (0x1402fe780, LTCG).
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

static FORCEINLINE float Atan2f_w6c(float y, float x)
{
    __m128 v = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return (_mm_cvtss_f32(Atan2Turns_1402FE780((const float*)&v)) * 6.2831854820251465f) * 180.0f / 3.1415927410125732f;
}

// @decomp va=0x14042c5d0 symbol=VectorAngles_42c5d0 status=cleaned name=sub_14042c5d0 subsys=rendering
extern "C" DECOMP_NOINLINE void VectorAngles_42c5d0(const float* forward, float* angles)
{
    float yaw, pitch;
    if (forward[1] == 0.0f && forward[0] == 0.0f)
    {
        yaw = 0.0f;
        if (forward[2] > 0.0f)
            pitch = 270.0f;
        else
            pitch = 90.0f;
    }
    else
    {
        yaw = Atan2f_w6c(forward[1], forward[0]);
        if (yaw < 0.0f)
            yaw += 360.0f;
        float tmp = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(forward[0] * forward[0] + forward[1] * forward[1])));
        pitch = Atan2f_w6c(-forward[2], tmp);
        if (pitch < 0.0f)
            pitch += 360.0f;
    }
    angles[0] = pitch;
    angles[1] = yaw;
    angles[2] = 0.0f;
}

extern "C" __declspec(dllexport) void __keep_VectorAngles_42c5d0(const float* forward, float* angles)
{
    VectorAngles_42c5d0(forward, angles);
}
extern "C" __declspec(dllexport) __m128 __keep_Atan2Turns_1402FE780(const float* input)
{
    return Atan2Turns_1402FE780(input);
}
