// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>
#include <algorithm>

// --- Merged from zq2e_axis.cpp ---
namespace src_m0 {
namespace RenderMathCephes
{

struct Vec3 { float x, y, z; };
struct Matrix3x4 { float m[3][4]; };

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

// @decomp va=0x14042c990 symbol=AxisAngleToMatrix3x4_14042C990 status=cleaned name=AxisAngleToMatrix3x4 subsys=rendering
extern "C" void AxisAngleToMatrix3x4_14042C990(const Vec3* axis, float angleDeg, Matrix3x4* out)
{
    float s, c;
    SinCosFast(angleDeg * 0.01745329238474369f, &s, &c);
    float yy = axis->y * axis->y;
    float zz = axis->z * axis->z;
    float xx = axis->x * axis->x;
    float t = 1.0f - c;

    out->m[0][0] = xx + (1.0f - xx) * c;
    const float axisX1 = reinterpret_cast<const Vec3*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(axis))))->x;
    out->m[1][0] = (axisX1 * axis->y) * t + s * axis->z;
    const float axisX2 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[2][0] = (axisX2 * axis->z) * t - s * axis->y;

    const float axisX3 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[0][1] = (axisX3 * axis->y) * t - s * axis->z;
    out->m[1][1] = yy + (1.0f - yy) * c;
    out->m[2][1] = (axis->y * axis->z) * t + s * axis->x;

    const float axisX4 = static_cast<const volatile Vec3*>(axis)->x;
    out->m[0][2] = (axisX4 * axis->z) * t + s * axis->y;
    out->m[1][2] = (axis->y * axis->z) * t - s * static_cast<const volatile Vec3*>(axis)->x;
    out->m[2][2] = zz + (1.0f - zz) * c;

    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
}

}
} // namespace src_m0

// --- Merged from zq2e_inverse.cpp ---
namespace src_m1 {
namespace
{
struct Matrix
{
    float m[3][4];
};

static FORCEINLINE void Exchange(float& a, float& b)
{
    const float old = a;
    a = b;
    b = old;
}
}

// @decomp va=0x14042b580 symbol=InvertUniformScaledTransform_14042B580 status=cleaned name=InvertUniformScaledTransform subsys=rendering
extern "C" DECOMP_NOINLINE void InvertUniformScaledTransform_14042B580(const Matrix& input, Matrix& output)
{
    if (&input == &output)
    {
        Exchange(output.m[0][1], output.m[1][0]);
        Exchange(output.m[0][2], output.m[2][0]);
        Exchange(output.m[1][2], output.m[2][1]);
    }
    else
    {
        output.m[0][0] = input.m[0][0];
        output.m[0][1] = input.m[1][0];
        output.m[0][2] = input.m[2][0];
        output.m[1][0] = input.m[0][1];
        output.m[1][1] = input.m[1][1];
        output.m[1][2] = input.m[2][1];
        output.m[2][0] = input.m[0][2];
        output.m[2][1] = input.m[1][2];
        output.m[2][2] = input.m[2][2];
    }

    const float z = input.m[0][2];
    const float y = input.m[0][1];
    const float x = input.m[0][0];
    const float scale = 1.0f / (y * y + x * x + z * z);
    output.m[0][0] *= scale;
    volatile Matrix& scaled = output;
    scaled.m[0][1] *= scale;
    scaled.m[0][2] *= scale;
    scaled.m[1][0] *= scale;
    scaled.m[1][1] *= scale;
    scaled.m[1][2] *= scale;
    scaled.m[2][0] *= scale;
    scaled.m[2][1] *= scale;
    scaled.m[2][2] *= scale;

    const float ty = static_cast<const volatile Matrix&>(input).m[1][3];
    const float tx = static_cast<const volatile Matrix&>(input).m[0][3];
    const float py = ty * output.m[0][1];
    const float px = tx * reinterpret_cast<Matrix*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&output))))->m[0][0];
    const float tz = input.m[2][3];
    const float pz = tz * output.m[0][2];
    scaled.m[0][3] = -(px + py + pz);

    const float y1 = ty * output.m[1][1];
    const float x1 = tx * output.m[1][0];
    const float z1 = tz * output.m[1][2];
    scaled.m[1][3] = -(y1 + x1 + z1);

    const float y2 = ty * output.m[2][1];
    const float x2 = tx * output.m[2][0];
    const float z2 = tz * output.m[2][2];
    scaled.m[2][3] = -(y2 + x2 + z2);
}
} // namespace src_m1

// --- Merged from zqnt_fadealpha.cpp ---
namespace src_m2 {
namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        int (*MipSize)(Texture*, int);
        void* unused[2];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
    byte reserved[0x18];
    byte fadeLevel, minAlpha;
};

static FORCEINLINE byte Level(int n, const int& count)
{
    if (n < 1)
        return 1;
    if (n > count)
        return byte(count);
    return n;
}

static FORCEINLINE float Saturate(float t)
{
    if (t < 0.0f)
        return 0.0f;
    if (t > 1.0f)
        return 1.0f;
    return t;
}
}

// @decomp va=0x1405a5240 symbol=FadeAlpha_1405A5240 status=cleaned name=FadeAlpha::vfunc_50 subsys=physics
extern "C" DECOMP_NOINLINE void FadeAlpha_1405A5240(Texture* texture)
{
    for (int mip = 0; mip < texture->mips; ++mip)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
        int count = width * height * depth;
        byte level = Level(texture->fadeLevel, texture->mips);
        float scale = Saturate(float(mip) / float(level));
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < texture->faces; ++face)
            {
                struct Color { byte r, g, b, a; };
                Color* p = (Color*)texture->methods->ImageData(texture, frame, face, mip);
                const int offset = count * int(sizeof(Color));
                Color* end = reinterpret_cast<Color*>(size_t(p) + offset);
                for (; p < end; ++p)
                {
                    p->a = byte(int(p->a * scale));
                    p->a = p->a < texture->minAlpha ? texture->minAlpha : p->a;
                }
            }
        }
    }
}
} // namespace src_m2

// --- Merged from zqrd_eval.cpp ---
namespace src_m3 {
// Rendering: evaluates a bytecode integer expression program.

namespace
{
union Value
{
    int integer;
    float real;
};

struct State
{
    const byte* code;
    unsigned depth;
    Value stack[29];
};

using IntOp = int (*)(int, State*);
using FloatOp = float (*)(float, State*);
extern "C" IntOp g_IntOps_141312D40[];
extern "C" FloatOp g_FloatOps_141312AB0[];
}

// @decomp va=0x1404384b0 symbol=EvaluateExpression_1404384B0 status=cleaned name=EvaluateExpression subsys=rendering
extern "C" DECOMP_NOINLINE int EvaluateExpression_1404384B0(const byte* code)
{
    __declspec(align(64)) State state;
    state.code = code;
    state.depth = 0;
    Value result;
    result.integer = 0;
    byte op = *state.code;
    for (;;)
    {
        if (op & 0x40)
        {
            int value = result.integer;
            do
            {
                ++state.code;
                value = g_IntOps_141312D40[op](value, &state);
                op = *state.code;
            } while (op & 0x40);
            result.integer = value;
            continue;
        }
        if (op & 0x80)
        {
            float value = result.real;
            do
            {
                ++state.code;
                value = g_FloatOps_141312AB0[op](value, &state);
                op = *state.code;
            } while (op & 0x80);
            result.real = value;
            continue;
        }
        // The compiler emits conversion and comparison opcodes in the range 1 through 14.
        switch (op)
        {
        case 1: return result.integer;
        case 2: result.integer = state.stack[--state.depth].real == result.real; break;
        case 3: result.integer = state.stack[--state.depth].real != result.real; break;
        case 4: result.integer = state.stack[--state.depth].real > result.real; break;
        case 5: result.integer = state.stack[--state.depth].real < result.real; break;
        case 6: result.integer = state.stack[--state.depth].real >= result.real; break;
        case 7: result.integer = state.stack[--state.depth].real <= result.real; break;
        case 8: result.integer = result.real != 0; break;
        case 9:
        case 10:
        {
            Value& value = state.stack[state.depth - _mm_cvtsi128_si32(_mm_cvtsi32_si128(op - 8))];
            value.integer = value.real != 0;
            break;
        }
        case 11: result.real = float(result.integer); break;
        case 12:
        case 13:
        {
            Value& value = state.stack[state.depth - _mm_cvtsi128_si32(_mm_cvtsi32_si128(op - 11))];
            value.real = float(value.integer);
            break;
        }
        case 14: result.integer = int(result.real); break;
        default: __assume(0);
        }
        ++state.code;
        op = *state.code;
    }
}
} // namespace src_m3

// --- Merged from zqrd_gain.cpp ---
namespace src_m4 {
// Rendering: evaluates a gain curve using precomputed bias power tables.


namespace
{
extern "C" const float g_BiasPowers_14130B6C0[];
extern "C" float Powf_1411C57C0(float base, float power);

static FORCEINLINE u32 BiasIndex(float bias, __m128 unit, float half)
{
    __m128 index = _mm_max_ss(_mm_set_ss(bias), _mm_setzero_ps());
    index = _mm_min_ss(index, unit);
    return static_cast<u32>(_mm_cvtss_f32(index) * 40.0f + half);
}
}

// @decomp va=0x14042d710 symbol=EvaluateGainCurve_14042D710 status=cleaned name=EvaluateGainCurve subsys=rendering
extern "C" DECOMP_NOINLINE float EvaluateGainCurve_14042D710(float value, float gain)
{
    const float unit = 1.0f;
    const __m128 upper = _mm_set_ss(unit);
    const float half = 0.5f;
    const float doubled = value * 2.0f;
    if (value < half)
        return Powf_1411C57C0(doubled, g_BiasPowers_14130B6C0[BiasIndex(unit - gain, upper, half)]) * half;
    return unit - Powf_1411C57C0(2.0f - doubled, g_BiasPowers_14130B6C0[BiasIndex(unit - gain, upper, half)]) * half;
}
} // namespace src_m4

// --- Merged from zqrd_partial.cpp ---
namespace src_m5 {
// Rendering: implements SortHighWeights, SortLowWeights.

namespace
{
struct Weight { int index; float weight; };
extern "C" Weight g_Weights_1699EF320[];
extern "C" Weight g_Weights_169BEF320[];
}

// @decomp va=0x1403ebb80 symbol=SortHighWeights_1403EBB80 status=cleaned name=SortHighWeights subsys=rendering
extern "C" DECOMP_NOINLINE void SortHighWeights_1403EBB80(Weight* first, Weight* mid, Weight* last)
{
    first = g_Weights_1699EF320;
    auto less = [](const Weight& a, const Weight& b) { return a.weight > b.weight; };
    if (first == mid)
        return;
    std::_Make_heap_unchecked(first, mid, less);
    for (Weight* next = mid; next < last; ++next)
    {
        if (less(*next, *first))
        {
            Weight value = *next;
            std::_Pop_heap_hole_unchecked(first, mid, next, std::move(value), less);
        }
    }
    std::_Sort_heap_unchecked(first, mid, less);
}

// @decomp va=0x1403ebe50 symbol=SortLowWeights_1403EBE50 status=cleaned name=SortLowWeights subsys=rendering
extern "C" DECOMP_NOINLINE void SortLowWeights_1403EBE50(Weight* first, Weight* mid, Weight* last)
{
    first = g_Weights_169BEF320;
    auto less = [](const Weight& a, const Weight& b) { return a.weight < b.weight; };
    if (first == mid)
        return;
    std::_Make_heap_unchecked(first, mid, less);
    for (Weight* next = mid; next < last; ++next)
    {
        if (less(*next, *first))
        {
            Weight value = *next;
            std::_Pop_heap_hole_unchecked(first, mid, next, std::move(value), less);
        }
    }
    std::_Sort_heap_unchecked(first, mid, less);
}
} // namespace src_m5
