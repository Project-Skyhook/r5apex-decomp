#pragma once

#include "control_point_position.h"
#include <intrin.h>
#include <cstddef>
#include <cstring>

namespace ParticleProjection
{
struct Matrix;

template<size_t Offset>
struct Settings
{
    byte pad[Offset];
    int input, output;
    float limit;
};

using Context = ParticleStorage::ParticleCollection;

struct Renderer
{
    struct Methods
    {
        void* pad[28];
        void (*dimensions)(Renderer*, float*, float*);
        Matrix* (*projection)(Renderer*, bool);
    }* methods;
};

struct Manager
{
    byte pad[0x1a0];
    Renderer* renderer;
};

extern "C" Manager* g_Manager_14D4E6D68;
extern "C" bool Project_140F4F6F0(const Vector*, Vector*, const Matrix*);
extern "C" void SetPoint_140AAEE10(Context*, int, const Vector*);

FORCEINLINE float Maximum(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

FORCEINLINE float Minimum(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

template<void (*SetPoint)(Context*, int, const Vector*), size_t Offset>
static FORCEINLINE void Project(Settings<Offset>* self, Context* ctx)
{
    if (self->output < 0)
        return;
    int index = self->input;
    index = index < ctx->count - 1 ? index : ctx->count - 1;
    const Vector& point = static_cast<volatile Context*>(ctx)->points[index < 0 ? 0 : index].position;
    bool useView = (ctx->flags >> 25) & 1;
    Vector source;
    const auto xy = _mm_load_sd(reinterpret_cast<const double*>(&point));
    std::memcpy(&source.z, &point.z, sizeof(float));
    _mm_store_sd(reinterpret_cast<double*>(&source), xy);
    Renderer* renderer = g_Manager_14D4E6D68->renderer;
    Vector out;
    Matrix* projection = renderer->methods->projection(renderer, useView);
    bool behind = Project_140F4F6F0(&source, &out, projection);
    float width, height;
    renderer->methods->dimensions(renderer, &width, &height);
    float factor = 100.f / Maximum(Maximum(width, height), 1.f);
    width *= factor;
    height *= factor;
    out.x *= width;
    out.y *= height;
    out.z = behind ? -self->limit : 0.f;
    if (self->limit > 0.f)
    {
        out.x = Minimum(Maximum(out.x, -self->limit), self->limit);
        out.y = Minimum(Maximum(out.y, -self->limit), self->limit);
    }
    SetPoint(ctx, self->output, &out);
}
}
