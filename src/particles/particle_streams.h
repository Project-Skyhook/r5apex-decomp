#pragma once

#include "tier0/platform.h"

namespace ParticleStreams
{
struct SpriteDefinition
{
    byte reserved00[0x93];
    bool suppressSprites;
};
struct Collection
{
    byte reserved00[0x20];
    void* streamMaterial;
    byte reserved28[0x70];
    SpriteDefinition* definition;
    byte reservedA0[0x188];
    float* data[25];
    size_t strides[25];
};
struct Stream
{
    size_t step;
    float* base;
};
struct State
{
    Stream streams[8];
    float x, y, scaledX, scaledY;
    void* first;
    void* second;
    Collection* collection;
    int index;
};
static FORCEINLINE void Initialize(State* self, Collection* source, bool,
    float x, float y, void* first, void* second)
{
    self->collection = source;
    self->streams[0].step = source->strides[0] / 4;
    self->streams[0].base = source->data[0];
    self->streams[1].step = source->strides[4] / 4;
    self->streams[1].base = source->data[4];
    self->streams[2].step = source->strides[12] / 4;
    self->streams[2].base = source->data[12];
    self->streams[3].step = source->strides[6] / 4;
    self->streams[3].base = source->data[6];
    self->streams[4].step = source->strides[23] / 4;
    self->streams[4].base = source->data[23];
    self->streams[5].step = source->strides[8] / 4;
    self->streams[5].base = source->data[8];
    self->streams[6].step = source->strides[9] / 4;
    self->streams[6].base = source->data[9];
    self->streams[7].step = source->strides[13] / 4;
    self->streams[7].base = source->data[13];
    self->x = x;
    self->y = y;
    self->scaledX = x * 512.0f;
    self->scaledY = y * 512.0f;
    self->first = first;
    self->second = second;
    self->index = 0;
}
}
