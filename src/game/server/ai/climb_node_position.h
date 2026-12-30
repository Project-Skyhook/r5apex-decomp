#pragma once

#include "tier0/platform.h"
#include "mathlib/fast_sincos.h"

namespace AIClimb
{
struct Vector
{
    float x, y, z;

    Vector operator+(const Vector& rhs) const { return {x + rhs.x, y + rhs.y, z + rhs.z}; }
    Vector operator-(const Vector& rhs) const { return {x - rhs.x, y - rhs.y, z - rhs.z}; }
    Vector operator*(float n) const { return {x * n, y * n, z * n}; }
    Vector cross(const Vector& v) const { return {y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x}; }
};
struct Hull
{
    byte pad[12];
    Vector minimum, maximum;
    byte tail[28];
};
extern Hull hulls_1427C2860[];
struct Node
{
    int id;
    Vector position;
    float offsets[5];
    float yaw;
    int type;
    int flags;
};

static FORCEINLINE Vector* GetNodePosition(Node* self, Vector* __restrict out, int hull)
{
    if (self->type == 2)
    {
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z + self->offsets[hull];
    }
    else if (self->type == 4)
    {
        auto& bounds = hulls_1427C2860[hull];
        float radius = float((bounds.maximum.x - bounds.minimum.x) * 0.5 + 8.0);
        __m128 angles = MathLib::FastSinCos(self->yaw * 0.01745329238474369f);
        float c = _mm_cvtss_f32(angles);
        float s = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(angles), 0x55)));
        Vector forward{c, s, 0};
        Vector pos;
        if (self->flags & 4)
            pos = self->position + forward * radius;
        else if (self->flags & 8)
            pos = self->position - forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else if (self->flags & 16)
            pos = self->position + forward.cross({0, 0, 1}) * (2 * radius) - forward * radius;
        else
            pos = self->position - forward * radius;
        out->x = pos.x;
        out->y = pos.y;
        out->z = pos.z + self->offsets[hull];
    }
    else
        *out = self->position;
    return out;
}
}
