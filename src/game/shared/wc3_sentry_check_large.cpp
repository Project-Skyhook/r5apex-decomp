// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CNPC_SentryTurret::SentryCanTarget implementation.
#include <intrin.h>
#include "tier0/platform.h"

struct Entity
{
    void* methods;
    u32 handle;
};

template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}


#include "tier0/platform.h"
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



extern "C" float g_MinLength_163FEA524;
extern "C" void Muzzle_140E9B940(Entity*, Vector*);

extern "C" bool InArc_141039FC0(const Vector*, Entity*, float);
extern "C" bool SameTeam_140BB6A40(int, int);
extern "C" bool Hostile_140BB6920(int, int);

// @decomp va=0x14103a080 symbol=SentryCanTarget_14103A080 status=cleaned name=CNPC_SentryTurret::SentryCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SentryCanTarget_14103A080(Entity* self, Entity* target)
{
    float arc = Field<float>(self, 0x6720);
    if (arc >= 0.f && arc < 180.f)
    {
        struct Temp
        {
            Vector center;
            int pad;
            Vector muzzle;
            int pad2;
            Vector angles;
        } points;
        Vector& center = points.center;
        Vector& muzzle = points.muzzle;
        Vector& angles = points.angles;
        Muzzle_140E9B940(self, &muzzle);
        Call<void>(target, 0x4a8, &center);
        float x = center.x - muzzle.x;
        float y = center.y - muzzle.y;
        float z = center.z - muzzle.z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        float inv = 1.f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        muzzle.x = x*inv;
        muzzle.y = y*inv;
        muzzle.z = z*inv;
        VectorAngles_14042C5D0(&muzzle, &angles);
        if (!(Field<float>(self, 0x6720) < 0.f) && !InArc_141039FC0(&angles, self, Field<float>(self, 0x6720)))
            goto reject;
    }
    if (!Field<byte>(target, 0x638))
    {
    reject:
        return false;
    }
    Entity* npc = Call<bool>(target, 0x230) ? target : nullptr;
    if (Field<int>(self, 0x594) < 2 || Field<int>(target, 0x594) < 2)
        return false;
    if (SameTeam_140BB6A40(Field<int>(target, 0x594), Field<int>(self, 0x594)))
        return false;
    if (npc && !Call<bool>(npc, 0xd68, self))
        return false;
    if (Call<int>(target, 0x1e8) != 3 && Field<int>(target, 0x594) >= 2 &&
        !Hostile_140BB6920(Field<int>(self, 0x594), Field<int>(target, 0x594)))
        return false;
    return true;
}
