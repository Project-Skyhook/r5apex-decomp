#include "tier0/platform.h"
#include "mathlib/vector.h"
#include "mathlib/sincos_simd.h"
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

    const __m128 angles = SinCosRadiansSIMD(rotation);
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
