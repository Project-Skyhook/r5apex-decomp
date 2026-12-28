#include "tier0/platform.h"
#include <float.h>
#include <math.h>
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client shadow bounds, AABB, and easing math helpers
// ---------------------------------------------------------------------------

struct Vec3GW8
{
    float x, y, z;
};

struct VMatrixGW8
{
    float m[4][4];
};

struct ShadowMgrEntryGW8
{
    u8 pad_00[0x140];
};

struct ShadowMgrPoolGW8
{
    u8                pad_00[0x70];
    ShadowMgrEntryGW8 entries[1]; // +0x70, stride 0x140
};

struct CClientShadowMgrGW8
{
    u8                pad_00[0x1d0];
    ShadowMgrPoolGW8* m_pPool; // +0x1d0
};

struct OrientedCapsuleGW8
{
    Vec3GW8 m_vecOrigin; // +0x00
    Vec3GW8 m_vecAngles; // +0x0c
    float   m_flRadius;  // +0x18
    u32     pad_1c;
    float   m_flMax;     // +0x20
    float   m_flMin;     // +0x24
};

extern "C"
{
    void ShadowMgr_GetProjMatrix(const ShadowMgrEntryGW8* pEntry, VMatrixGW8* pOut);
    void Vector3DMultiplyPositionProjective_W8(const VMatrixGW8* pMat, const Vec3GW8* pIn, Vec3GW8* pOut);
    void AngleVectors_RightUp(const Vec3GW8* pAng, Vec3GW8* pRight, Vec3GW8* pUp);
}

static __forceinline void UpdateBoundsGW8(const Vec3GW8& pt, Vec3GW8* pMins, Vec3GW8* pMaxs)
{
    pMins->x = pMins->x < pt.x ? pMins->x : pt.x;
    pMins->y = pMins->y < pt.y ? pMins->y : pt.y;
    pMins->z = pMins->z < pt.z ? pMins->z : pt.z;
    pMaxs->x = pMaxs->x > pt.x ? pMaxs->x : pt.x;
    pMaxs->y = pMaxs->y > pt.y ? pMaxs->y : pt.y;
    pMaxs->z = pMaxs->z > pt.z ? pMaxs->z : pt.z;
}

static __forceinline __m128 FastSinCosVecGW8(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

static __forceinline float FastCosfVecGW8(float x)
{
    return _mm_cvtss_f32(FastSinCosVecGW8(x));
}

static __forceinline float FastSinfVecGW8(float x)
{
    __m128 sc = FastSinCosVecGW8(x);
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

extern "C" {

// @decomp va=0x1406b5640 symbol=EaseInSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_7 subsys=client_entities
float EaseInSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastCosfVecGW8((flTime / flDuration) * 1.5707963705062866f);
    return (flDelta - flDelta * k) + flStart;
}

// @decomp va=0x1406b5760 symbol=EaseOutSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_8 subsys=client_entities
float EaseOutSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastSinfVecGW8((flTime / flDuration) * 1.5707963705062866f);
    return k * flDelta + flStart;
}

// @decomp va=0x1406b5870 symbol=EaseInOutSineScalarW8 status=cleaned name=C_NPC_SentryTurret::vfunc_9 subsys=client_entities
float EaseInOutSineScalarW8(float flStart, float flDelta, float flTime, float flDuration)
{
    float k = FastCosfVecGW8((flTime / flDuration) * 3.1415927410125732f) - 1.0f;
    return flStart - (flDelta * 0.5f) * k;
}

} // extern "C"
