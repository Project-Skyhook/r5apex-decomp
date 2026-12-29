// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Settings
{
    byte pad[0x19e0];
    bool customEye;
    byte pad2[0x1a7c - 0x19e1];
    Vector crouchEye;
    byte pad3[0x1e10 - 0x1a88];
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x310 - 0x234];
    unsigned parent;
    byte pad3[0x450 - 0x314];
    Vector origin, angles;
    byte pad4[0x56c - 0x468];
    Vector viewOffset;
    byte pad5[0x5b40 - 0x578];
    int settings;
    byte pad6[0x63fd - 0x5b44];
    bool crouching;
    byte pad7[0x6594 - 0x63fe];
    float transform[3][4];
};
struct Entry
{
    NPC* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* BaseEyePosition_140B59A00(NPC*, Vector*);

static __forceinline __m128 FastSinCos(float x)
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

static __forceinline void SinCosFast(float x, float* pSin, float* pCos)
{
    __m128 sc = FastSinCos(x);
    *pCos = _mm_cvtss_f32(sc);
    *pSin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

DECOMP_NOINLINE void RotateVecZDeg_14042D5B0(const Vector* pIn, float angleDeg, Vector* pOut)
{
    if (pIn == pOut)
    {
        Vector tmp;
        tmp.x = pIn->x;
        tmp.y = pIn->y;
        tmp.z = pIn->z;
        RotateVecZDeg_14042D5B0(&tmp, angleDeg, pOut);
        return;
    }
    float s, c;
    SinCosFast(angleDeg * 0.017453292519943295f, &s, &c);
    pOut->x = c * pIn->x - s * pIn->y;
    pOut->y = c * pIn->y + s * pIn->x;
    pOut->z = pIn->z;
}

__forceinline float Dot(const Vector& v, const float* row)
{
    return v.x*row[0] + v.y*row[1] + v.z*row[2];
}
}

// @decomp va=0x140e9b940 symbol=NpcEyePosition_140E9B940 status=cleaned name=NpcEyePosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* NpcEyePosition_140E9B940(NPC* npc, Vector* out)
{
    union { Vector rotated; Vector offset; Vector storage[2]; };
    if (npc->crouching)
    {
        float x, y, z;
        if (g_Settings_165E4B850[npc->settings].customEye)
        {
            offset = g_Settings_165E4B850[npc->settings].crouchEye;
            y = offset.y;
            z = offset.z;
            x = static_cast<const volatile Vector&>(offset).x;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 35.0f;
        }
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        out->x = x + npc->origin.x;
        out->y = y + npc->origin.y;
        out->z = z + npc->origin.z;
        return out;
    }

    unsigned handle = npc->parent;
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
        {
            BaseEyePosition_140B59A00(npc, out);
            return out;
        }
    }
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    RotateVecZDeg_14042D5B0(&npc->viewOffset, _mm_cvtss_f32(_mm_set1_ps(npc->angles.y)), &rotated);
    float x = Dot(rotated, npc->transform[0]);
    float y = Dot(rotated, npc->transform[1]);
    float z = Dot(rotated, npc->transform[2]);
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    out->x = x + npc->origin.x;
    out->y = y + npc->origin.y;
    out->z = z + npc->origin.z;
    return out;
}
