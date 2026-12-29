// Quaternion, axis-angle, disk sampling, and basis vector math routines.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

#include "tier0/platform.h"
#include <emmintrin.h>
#include <pmmintrin.h>
#include <math.h>

// --- math_cephes_sincos ---
namespace W12CephesSinCos
{

struct Vec3W12 { float x, y, z; };
struct Vec2W12 { float x, y; };
struct QuatW12 { float x, y, z, w; };

struct IUniformRandomStreamW12
{
    virtual void SetSeed(int iSeed) = 0;
    virtual void Pad1() = 0;
    virtual float RandomFloat(float flMinVal, float flMaxVal) = 0;
};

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

static __forceinline float FastSinf(float x)
{
    __m128 sc = FastSinCos(x);
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

// @decomp va=0x14042e810 symbol=QuatFromAxisAngleDeg_14042E810 status=cleaned name=QuatFromAxisAngleDeg subsys=rendering
extern "C" void QuatFromAxisAngleDeg_14042E810(const float* axis, float angleDeg, float* outQuat)
{
    float s, c;
    SinCosFast((angleDeg * 0.017453292519943295f) * 0.5f, &s, &c);
    outQuat[0] = s * axis[0];
    outQuat[1] = s * axis[1];
    outQuat[2] = s * axis[2];
    outQuat[3] = c;
}

// @decomp va=0x14042d5b0 symbol=RotateVecZDeg_14042D5B0 status=cleaned name=RotateVecZDeg subsys=rendering
extern "C" void RotateVecZDeg_14042D5B0(const Vec3W12* pIn, float angleDeg, Vec3W12* pOut)
{
    if (pIn == pOut)
    {
        Vec3W12 tmp;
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

// @decomp va=0x140430a30 symbol=RandomPointInUnitDisk_140430A30 status=cleaned name=RandomPointInUnitDisk subsys=rendering
extern "C" float RandomPointInUnitDisk_140430A30(Vec2W12* pOut, IUniformRandomStreamW12* pStream)
{
    float r = powf(pStream->RandomFloat(0.0f, 1.0f), 0.5f);
    float phi = pStream->RandomFloat(0.0f, 1.0f) * 6.2831854820251465f;
    float s, c;
    SinCosFast(phi, &s, &c);
    pOut->x = c * r;
    pOut->y = s * r;
    return r;
}

// @decomp va=0x14042e120 symbol=QuaternionScaleAngle_14042E120 status=cleaned name=QuaternionScaleAngle subsys=rendering
extern "C" void QuaternionScaleAngle_14042E120(const QuatW12* pIn, float flScale, QuatW12* pOut)
{
    float x = pIn->x, y = pIn->y, z = pIn->z;
    float mag = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    mag = (mag < 1.0f) ? mag : 1.0f;
    float s = FastSinf(asinf(mag) * flScale);
    float denom = mag + 1.1920929e-07f;
    float k = s / denom;
    pOut->x = pIn->x * k;
    pOut->y = pIn->y * k;
    pOut->z = pIn->z * k;
    float w2 = 1.0f - s * s;
    if (w2 < 0.0f)
        w2 = 0.0f;
    float w = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(w2)));
    if (pIn->w < 0.0f)
        w = -w;
    pOut->w = w;
}

} // namespace W12CephesSinCos

// --- rend2_matrix_quat ---
namespace QuaternionMath
{

struct Vector { float x, y, z; };
struct Quaternion { float x, y, z, w; };

// Converts a unit quaternion into forward, right, and up basis vectors.
// @decomp va=0x14042e560 symbol=QuaternionVectors_14042E560 status=cleaned name=QuaternionVectors subsys=rendering
extern "C" void QuaternionVectors_14042E560(const Quaternion& q, Vector* pForward, Vector* pRight, Vector* pUp)
{
    pForward->x = (float)(1.0 - 2.0 * q.y * q.y - 2.0 * q.z * q.z);
    pForward->y = (float)(2.0 * q.x * q.y + 2.0 * q.w * q.z);
    pForward->z = (float)(2.0 * q.x * q.z - 2.0 * q.w * q.y);

    pRight->x = -(2.0f * q.x * q.y - 2.0f * q.w * q.z);
    pRight->y = -(1.0f - 2.0f * q.x * q.x - 2.0f * q.z * q.z);
    pRight->z = -(2.0f * q.y * q.z + 2.0f * q.w * q.x);

    pUp->x = 2.0f * q.x * q.z + 2.0f * q.w * q.y;
    pUp->y = 2.0f * q.y * q.z - 2.0f * q.w * q.x;
    pUp->z = 1.0f - 2.0f * q.x * q.x - 2.0f * q.y * q.y;
}

// Aligns quaternion q to the same hemisphere as p by negating q when ||p-q||^2 > ||p+q||^2.
// @decomp va=0x14042d7f0 symbol=QuaternionAlign_14042D7F0 status=cleaned name=QuaternionAlign subsys=rendering
extern "C" void QuaternionAlign_14042D7F0(const float* p, const float* q, float* qt)
{
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        a += (p[i] - q[i]) * (p[i] - q[i]);
        b += (p[i] + q[i]) * (p[i] + q[i]);
    }

    if (a > b)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = -q[i];
    }
    else if (qt != q)
    {
        for (int i = 0; i < 4; ++i)
            qt[i] = q[i];
    }
}

} // namespace QuaternionMath

