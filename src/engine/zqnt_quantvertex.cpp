#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weights { unsigned v[4]; };
struct SkinnedVertex { Weights weights; float position[3]; unsigned normal; };

extern "C" const __m128 g_mask_1672151E0;
extern "C" const __m128i g_bias_16073ADB0;
extern "C" const __m128 g_hi_141312BB0;
extern "C" const __m128 g_lo_141312B40;
extern "C" const __m128 g_scale_1413009E0;

static FORCEINLINE unsigned DecodeNormal(unsigned packed)
{
    unsigned i = (packed >> 29) & 3;
    unsigned u = (packed >> 19) & 511;
    unsigned w = (packed >> 10) & 511;
    unsigned j = (0x124u >> (2 * i + 2)) & 3;
    unsigned k = (0x124u >> (2 * i + 4)) & 3;
    float a = packed & 0x10000000 ? -255.f : 255.f;
    float b = float(u) - 256.f;
    float c = float(w) - 256.f;
    float inv = _mm_cvtss_f32(_mm_rsqrt_ps(_mm_set1_ps(b * b + 65025.f + c * c)));
    // The fourth lane is discarded when packing the three normal components.
    float v[4];
    v[i] = inv * a;
    v[j] = inv * b;
    v[k] = inv * c;
    __m128 n = _mm_andnot_ps(g_mask_1672151E0, _mm_loadu_ps(v));
    __m128 hi = g_hi_141312BB0;
    __m128 lo = g_lo_141312B40;
    n = _mm_min_ps(_mm_max_ps(n, lo), hi);
    __m128i bias = g_bias_16073ADB0;
    n = _mm_mul_ps(n, g_scale_1413009E0);
    __m128i q = _mm_add_epi32(_mm_cvtps_epi32(n), bias);
    unsigned z = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0xfa)) & 1023;
    unsigned y = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0x55)) & 1023;
    unsigned x = _mm_cvtsi128_si32(q) & 1023;
    return (((z << 10) | y) << 10) | x;
}
}

// @decomp va=0x140455e90 symbol=Unpack_140455E90 status=cleaned name=Unpack_140455E90 subsys=engine_core
extern "C" void Unpack_140455E90(SkinnedVertex* __restrict dst, size_t count, size_t stride,
                                    const byte* positions, const Weights* weights, const byte* normals)
{
    for (size_t i = 0; i < count; ++i, ++dst, positions += stride, normals += stride)
    {
        float* out = dst->position;
        // The packed position stores 21 bits for X and Y and 22 bits for Z.
        u64 p = *reinterpret_cast<const u64*>(positions);
        float rawX = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p & 0x1fffff))));
        float rawY = _mm_cvtss_f32(_mm_set1_ps(float(unsigned((p >> 21) & 0x1fffff))));
        float rawZ = _mm_cvtss_f32(_mm_set1_ps(float(unsigned(p >> 42))));
        unsigned packed = *reinterpret_cast<const unsigned*>(normals);
        float scaledX = rawX * 0.0009765625f;
        float scaledY = rawY * 0.0009765625f;
        float scaledZ = rawZ * 0.0009765625f;
        float x = scaledX - 1024.f;
        float y = scaledY - 1024.f;
        float z = scaledZ - 2048.f;
        out[0] = x;
        out[1] = y;
        out[2] = z;
        dst->normal = DecodeNormal(packed);
        dst->weights = *weights++;
    }
}

