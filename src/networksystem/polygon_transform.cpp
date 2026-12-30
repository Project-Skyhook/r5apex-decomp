#include "networksystem/polygon_transform.h"

namespace
{
struct BatchOutElem
{
    f32 p0[3];   // +0x00
    f32 p1[3];   // +0x0c
    f32 q0[4];   // +0x18
    f32 q1[2];   // +0x28
    u64 tail;    // +0x30
}; // size 0x38

#pragma pack(push, 8)
struct Mat64
{
    __m128 r[6];
    u64 tail;
};
#pragma pack(pop)

}

// @decomp va=0x1402fef50 symbol=SimdBatch_Transform_1402FEF50 status=cleaned name=SimdBatch_Transform subsys=network
extern "C" s32 SimdBatch_Transform_1402FEF50(const __m128* mA, void* b, void* polygon, PolygonDraw::IndexBuffer* __restrict dst, PolygonDraw::Project checkFn)
{
    const auto* mB = static_cast<const Mat64*>(b);
    const auto* src = static_cast<const PolygonDraw::Polygon*>(polygon);
    u32 newUsed = src->count + dst->vertexCount;
    if (newUsed > dst->vertexCapacity)
        return 0;

    if (!checkFn(src, dst))
        return 0;

    u32 start = dst->vertexCount;
    const u64 itemOffset = static_cast<u64>(start) * sizeof(BatchOutElem) + 8;
    const unsigned __int64 firstOffsetBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<unsigned __int64>(itemOffset)));
    const u64 firstOffset = static_cast<u64>(firstOffsetBits);
    const unsigned __int64 offsetBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<unsigned __int64>(firstOffset)));
    const u64 offset = static_cast<u64>(offsetBits);
    dst->vertexCount = newUsed;
    u64 i = 0;
    if (i >= src->count)
        return 1;
    const float* c = &src->vertices[0].y;
    u8* __restrict out = reinterpret_cast<u8*>(dst->vertices) + offset;
    do
    {
        __m128 v = _mm_set1_ps(c[0]);
        __m128 u = _mm_set1_ps(c[-1]);
        c += 2;

        __m128 p0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(u, mA[1]), mA[0]), _mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mA[2])), v));
        _mm_storel_epi64(reinterpret_cast<__m128i*>(out - 8), _mm_castps_si128(p0));
        *reinterpret_cast<f32*>(out) = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(p0), 0xfa)));

        __m128 p1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mA[4])), u), mA[3]), _mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mA[5])), v));
        _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 4), _mm_castps_si128(p1));
        *reinterpret_cast<f32*>(out + 12) = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(p1), 0xfa)));

        __m128 q0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mB->r[1])), v), _mm_mul_ps(mB->r[0], u)), mB->r[2]);
        _mm_storeu_ps(reinterpret_cast<f32*>(out + 16), q0);

        __m128 q1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mB->r[4])), v), _mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(&mB->r[3])), u)), mB->r[5]);
        _mm_storel_epi64(reinterpret_cast<__m128i*>(out + 32), _mm_castps_si128(q1));
        *reinterpret_cast<u64*>(out + 40) = mB->tail;

        out += 0x38;
    } while (++i < src->count);
    return 1;
}
