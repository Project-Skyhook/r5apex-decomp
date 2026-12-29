// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: Client missile position scheduling.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Callback
{
    void (*function)(byte*);
    u64 data;
    int flags;
};
struct ThinkSlot
{
    Callback callback;
    byte reserved[24];
};
struct GlobalState
{
    byte pad[0x10];
    float time;
};
}

extern "C" GlobalState* g_ThinkGlobals_14171F448;
extern "C" int FindThink_1407D6F10(byte*, const char*);
extern "C" int RegisterThink_1407D6FA0(byte*, const char*);
extern "C" void UpdateThink_1407D7290(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_1407D6F10(self, name);
    if (index == -1)
        index = RegisterThink_1407D6FA0(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    Callback thunk = {callback, 0, 0};
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x788)[index].callback = thunk;
    UpdateThink_1407D7290(self, g_ThinkGlobals_14171F448->time, name);
}

struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        void* unused;
        float (*RandomFloat)(RandomStream*, float, float);
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};

extern "C" RandomStream* g_Random_14D415020;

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

struct Vector { float x, y, z; };

static FORCEINLINE float Degrees(float y, float x)
{
    float xy[4] = {y, y, x, x};
    float turns = _mm_cvtss_f32(Atan2Turns_1402FE780(xy));
    float result = turns * 6.28318548f * 180.f / 3.14159274f;
    return result < 0.f ? result + 360.f : result;
}

static DECOMP_NOINLINE void VectorAngles_14042C5D0(const Vector* v, Vector* a)
{
    float pitch, yaw;
    if (v->y == 0.f && v->x == 0.f)
    {
        yaw = 0.f;
        pitch = v->z > 0.f ? 270.f : 90.f;
    }
    else
    {
        yaw = Degrees(v->y, v->x);
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x*v->x + v->y*v->y)));
        pitch = Degrees(-v->z, length);
    }
    a->x = pitch;
    a->y = yaw;
    a->z = 0.f;
}

#include <immintrin.h>
#include "tier0/platform.h"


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

extern "C" void MissilePositionThink_140A06790(byte*);

// @decomp va=0x140a07c30 symbol=ScheduleMissilePosition_140A07C30 status=cleaned name=ScheduleMissilePosition subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScheduleMissilePosition_140A07C30(byte* self, const Vector* pos, const Vector* dir, int mode, bool flag, bool fixed)
{
    Field<bool>(self, 0x288e) = true;
    Field<bool>(self, 0x24d6) = true;
    Field<float>(self, 0x2494) = pos->x;
    Field<float>(self, 0x2498) = pos->y;
    Field<float>(self, 0x249c) = pos->z;
    Field<float>(self, 0x2858) = dir->x;
    Field<float>(self, 0x285c) = dir->y;
    Field<float>(self, 0x2860) = dir->z;
    Vector angles, forward, right, up;
    VectorAngles_14042C5D0(dir, &angles);
    AngleVectors_14042C3A0(&angles, &forward, &right, &up);
    Field<float>(self, 0x289c) = up.x;
    Field<float>(self, 0x28a0) = up.y;
    Field<float>(self, 0x28a4) = up.z;
    Field<float>(self, 0x28a8) = right.x;
    Field<float>(self, 0x28ac) = right.y;
    Field<volatile float>(self, 0x28b0) = right.z;
    Field<volatile bool>(self, 0x2898) = flag;
    Field<int>(self, 0x2894) = mode;
    Field<bool>(self, 0x2899) = fixed;
    Field<float>(self, 0x2890) = fixed ? 1.f : g_Random_14D415020->methods->RandomFloat(g_Random_14D415020, 0.9f, 1.f);
    Schedule(self, "MissilePositionThink", MissilePositionThink_140A06790);
}
