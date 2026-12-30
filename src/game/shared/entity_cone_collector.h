#pragma once
#include "mathlib/vector.h"
#include <intrin.h>

namespace EntitySearch
{
template<class Entity>
struct ConeCollector
{
    u8     pad_00[0x08];
    void** ents;       // +0x08
    float* dists;      // +0x10
    s32    count;      // +0x18
    float  minDot;     // +0x1c
    float  maxDist;    // +0x20
    u32    pad_24;
    Entity* owner;      // +0x28
    Vector forward;
    Vector origin;
};

template<class Entity>
static FORCEINLINE bool Collect(ConeCollector<Entity>* self, Entity* ent, const Vector& origin)
{
    float dx = origin.x - self->origin.x;
    float dy = origin.y - self->origin.y;
    float dz = origin.z - self->origin.z;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz)));
    if (self->maxDist != 0.0f && dist > self->maxDist)
        return true;
    float dot = (dy * self->forward.y + dx * self->forward.x + dz * self->forward.z) / dist;
    if (!(self->minDot > dot))
    {
        self->ents[self->count] = ent;
        self->dists[self->count] = dist;
        self->count++;
    }
    return true;
}
}
