#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Vertex
{
    Vector position;
    Vector normal;
    u32 rgba;
    float u;
    float v;
};

struct AtlasCoordinates
{
    float u0;
    float v0;
    float u1;
    float v1;
};

struct VertexBuffer
{
    const AtlasCoordinates* uv;
    unsigned count;
    unsigned capacity;
    Vertex* next;
};

// Reducing the first lane at a quarter turn gives cosine alongside sine.
static DECOMP_FORCEINLINE __m128 GetSineAndCosine(float angle)
{
    __m128 x = _mm_add_ps(_mm_set1_ps(angle), _mm_set_ss(1.5707963705062866f));
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(_mm_set1_ps(0.6366197466850281f), x));
    const __m128 reduced = _mm_cvtepi32_ps(quadrant);
    const __m128 sineMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_set1_epi32(1), quadrant), _mm_setzero_si128()));
    const __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(_mm_set1_epi32(2), quadrant), 30));

    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(1.57080078125f), reduced));
    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), reduced));
    x = _mm_sub_ps(x, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), reduced));
    const __m128 x2 = _mm_mul_ps(x, x);

    __m128 cosine = _mm_mul_ps(_mm_set1_ps(2.468598904670216e-05f), x2);
    cosine = _mm_add_ps(cosine, _mm_set1_ps(-0.0013888815883547068f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(0.0416666604578495f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(-0.5f));
    cosine = _mm_add_ps(_mm_mul_ps(cosine, x2), _mm_set1_ps(1.0f));

    __m128 sine = _mm_mul_ps(_mm_set1_ps(-0.0001958646171260625f), x2);
    sine = _mm_add_ps(sine, _mm_set1_ps(0.008332686498761177f));
    sine = _mm_add_ps(_mm_mul_ps(sine, x2), _mm_set1_ps(-0.16666662693023682f));
    sine = _mm_add_ps(_mm_mul_ps(sine, _mm_mul_ps(x2, x)), x);

    return _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(sineMask, cosine), _mm_and_ps(sineMask, sine)), sign);
}

template<bool Right, bool Top>
static DECOMP_FORCEINLINE void AddAttributes(VertexBuffer* buffer, u32 rgba)
{
    auto* dest = buffer->next;
    dest->normal.x = 0.0f;
    dest->normal.y = 0.0f;
    dest->normal.z = 1.0f;
    buffer->next->rgba = rgba;

    auto* vertex = buffer->next;
    const auto* uv = buffer->uv;
    const float v = Top ? uv->v0 : uv->v1;
    const float u = Right ? uv->u1 : uv->u0;

    vertex->u = u;
    vertex->v = v;
    ++buffer->next;
}

static DECOMP_FORCEINLINE void SetPosition(Vertex* vertex, float x, float y, float z)
{
    vertex->position.x = x;
    vertex->position.y = y;
    vertex->position.z = z;
}

}

// @decomp va=0x140715e70 symbol=AppendRotatedParticleVertices status=cleaned name=AppendRotatedParticleVertices subsys=client_entities
extern "C" DECOMP_NOINLINE void AppendRotatedParticleVertices(
    VertexBuffer* buffer, const Vector* center, const Vector* rgb, float alpha, float radius, float rotation)
{
    if (buffer->count + 4 > buffer->capacity)
        return;

    byte channels[4];
    channels[0] = static_cast<byte>(_mm_cvtss_si32(_mm_set_ss(rgb->x * 254.9f)));
    channels[1] = static_cast<byte>(_mm_cvtss_si32(_mm_set_ss(rgb->y * 254.9f)));
    channels[2] = static_cast<byte>(_mm_cvtss_si32(_mm_set_ss(rgb->z * 254.9f)));
    channels[3] = static_cast<byte>(_mm_cvtss_si32(_mm_set_ss(alpha * 254.9f)));

    u32 rgba;
    memcpy(&rgba, channels, sizeof(rgba));

    const __m128 angles = GetSineAndCosine(rotation);
    const float cosine = _mm_cvtss_f32(angles);
    const float sine = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(angles), 0x55)));
    const float plus = (sine + cosine) * radius;
    const float minus = (sine - cosine) * radius;

    SetPosition(buffer->next, minus + center->x, center->y - plus, center->z);
    AddAttributes<false, false>(buffer, rgba);
    SetPosition(buffer->next, center->x - plus, (cosine - sine) * radius + center->y, center->z);
    AddAttributes<false, true>(buffer, rgba);
    SetPosition(buffer->next, (cosine - sine) * radius + center->x, plus + center->y, center->z);
    AddAttributes<true, true>(buffer, rgba);
    SetPosition(buffer->next, plus + center->x, minus + center->y, center->z);
    AddAttributes<true, false>(buffer, rgba);
    buffer->count += 4;
}
