// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

namespace
{
extern "C" const __m128 g_Sign_141312B70;
extern "C" const __m128 g_Quarter_141312C50;
extern "C" const __m128 g_Eighth_1415BD340;
extern "C" const __m128d C15_1415BDE20, C13_1415BD6C0, C11_1415BDE90, C9_1415BD890;
extern "C" const __m128d C7_1415BDEA0, C5_1415BD8A0, C3_1415BDEC0, C1_1415BD8D0;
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

namespace
{
struct Vector { float x, y, z; };

static FORCEINLINE __m128 AtanPair(float y, float x)
{
    __m128 arguments = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
    return Atan2Turns_1402FE780(reinterpret_cast<const float*>(&arguments));
}

static FORCEINLINE float Degrees(__m128 turns)
{
    return _mm_cvtss_f32(turns) * 6.2831854820251465f * 57.295780181884766f;
}

static FORCEINLINE float Abs(float value)
{
    return static_cast<float>(fabs(static_cast<double>(value)));
}
}

static DECOMP_NOINLINE void VectorsToAngles_14042C710(const Vector* forward, const Vector* up, Vector* angles)
{
    const float fy = forward->y;
    const float fx = forward->x;
    const float uz = up->z;
    const float uy = up->y;
    const float cx = uy * forward->z - uz * fy;
    const float cy = fx * uz - up->x * forward->z;
    const float cz = up->x * fy - fx * uy;
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fy * fy + fx * fx)));
    if (horizontal > 0.001f)
    {
        angles->y = Degrees(AtanPair(fy, fx));
        const __m128 pitch = AtanPair(-forward->z, horizontal);
        angles->x = Degrees(pitch);
        const float rollTerm = cy * fx - cx * fy;
        const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Abs(cz)), _mm_set_ss(Abs(rollTerm))));
        float roll = 0.0f;
        if (scale != 0.0f)
            roll = Degrees(AtanPair(cz, rollTerm));
        angles->z = roll;
    }
    else
    {
        const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(Abs(cx)), _mm_set_ss(Abs(cy))));
        float yaw = 0.0f;
        if (scale != 0.0f)
            yaw = Degrees(AtanPair(-cx, cy));
        angles->y = yaw;
        angles->x = Degrees(AtanPair(-forward->z, horizontal));
        angles->z = 0.0f;
    }
}

extern "C" float Atan2_1412003A4(float, float);
extern "C" float Cos_141200FF0(float);
extern "C" float Sin_141203360(float);

// @decomp va=0x14098e650 symbol=Hud_ClampEllipse_14098E650 status=cleaned name=Hud::ClampToScreenEllipse subsys=hud_and_rui
extern "C" float Hud_ClampEllipse_14098E650(const Vector* forward, const Vector* direction, int* x, int* y, int width, int height, float scaleX, float scaleY)
{
    Vector up = { 0, 0, 1 };
    Vector view, target;
    VectorsToAngles_14042C710(forward, &up, &view);
    VectorsToAngles_14042C710(direction, &up, &target);
    float pitch = view.x + target.x;
    if (pitch < -75.0f)
        pitch = -75.0f;
    else if (pitch > 75.0f)
        pitch = 75.0f;
    pitch *= 2.0f;
    float yaw = view.y - target.y;
    if (yaw < 0)
        yaw += 360.0f;
    float angle = Atan2_1412003A4(pitch, 150.0f) * 57.2957763671875f;
    if (yaw > 30.0f && yaw < 330.0f) {
        angle = Atan2_1412003A4(pitch, yaw - 180.0f) * 57.2957763671875f;
    } else if (yaw >= 330.0f) {
        angle -= ((yaw - 360.0f + 30.0f) / 30.0f) * (90.0f + angle);
    } else {
        angle = (180.0f - angle - 270.0f) * (yaw / 30.0f) + 270.0f;
    }
    float radians = angle * 0.01745329238474369f;
    int cx = width / 2;
    *x = cx + int(Cos_141200FF0(radians) * (cx * scaleX));
    int cy = height / 2;
    *y = cy - int(Sin_141203360(radians) * (cy * scaleY));
    return angle;
}
