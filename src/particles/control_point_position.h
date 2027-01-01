#pragma once

#include "mathlib/vector.h"
#include <cstddef>

namespace ParticleStorage
{
struct ControlPoint
{
    Vector position;
    Vector previous;
    Vector forward;
    Vector axis24;
    Vector axis30;
    byte remaining[0x70 - 60];
};

struct ParticleCollection
{
    byte pad[0x40];
    int flags;
    byte gap44[8];
    int blocks;
    float time;
    byte gap54[8];
    int particleCount;
    byte gap60[0x0c];
    float interval;
    byte pad70[0x14c - 0x70];
    int count;
    ControlPoint* points;
    byte pad158[0x10];
    ParticleCollection* nextSibling;
    byte pad170[0x30];
    ParticleCollection* firstChild;
    byte pad1a8[8];
    u16 handle;
    u64 changedPoints;
    byte pad1c0[0x28];
    int highestControlPoint;
    byte pad1ec[0x228 - 0x1ec];
    byte* attributes[25];
    size_t strides[25];

    FORCEINLINE int ClampPoint(int index) const
    {
        return 0 > (index < count - 1 ? index : count - 1)
            ? 0 : (index < count - 1 ? index : count - 1);
    }
};
static_assert(sizeof(ControlPoint) == 0x70, "Control point stride");
static_assert(offsetof(ControlPoint, axis24) == 0x24, "Second direction");
static_assert(offsetof(ControlPoint, axis30) == 0x30, "Third direction");
static_assert(offsetof(ParticleCollection, blocks) == 0x4c, "Particle blocks");
static_assert(offsetof(ParticleCollection, time) == 0x50, "Collection time");
static_assert(offsetof(ParticleCollection, particleCount) == 0x5c, "Particle count");
static_assert(offsetof(ParticleCollection, count) == 0x14c, "Control point count");
static_assert(offsetof(ParticleCollection, points) == 0x150, "Control points");
static_assert(offsetof(ParticleCollection, firstChild) == 0x1a0, "Child collection");
static_assert(offsetof(ParticleCollection, changedPoints) == 0x1b8, "Control point change mask");
static_assert(offsetof(ParticleCollection, attributes) == 0x228, "Particle attributes");
static_assert(offsetof(ParticleCollection, strides) == 0x2f0, "Particle attribute strides");

}

extern "C" void SetControlPointPosition_1405A8B20(ParticleStorage::ParticleCollection* self, s32 index, const Vector* value);

// Basis arguments are forward, right, up. Storage keeps up at +0x24 and right at +0x30.
extern "C" void SetControlPointOrientation_1405A8BF0(
    ParticleStorage::ParticleCollection* self, s32 index, const Vector* forward, const Vector* right, const Vector* up);

struct matrix3x4_t;

extern "C" void GetControlPointTransform_140B18020(
    const ParticleStorage::ParticleCollection* self, int index, matrix3x4_t* out);
