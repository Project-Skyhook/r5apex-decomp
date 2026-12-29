// Particle stream initialization helper
#include "tier0/platform.h"

namespace ExtendedParticleStreams
{
struct Collection
{
    u8 pad[0x228];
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
    Stream extra[5];
};
}
using namespace ExtendedParticleStreams;

static DECOMP_NOINLINE void ParticleStreams_Init(State* self, Collection* source, int,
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

// @decomp va=0x140af5a20 symbol=ExtendedStreams_Init_140AF5A20 status=cleaned name=ExtendedStreams_Init subsys=particles
extern "C" DECOMP_NOINLINE void ExtendedStreams_Init_140AF5A20(State* self, Collection* source,
    int index, float x, void* first, void* second, bool includeLast)
{
    ParticleStreams_Init(self, source, index, x, 0.f, first, second);
    self->collection = source;
    self->extra[0].step = source->strides[2] / 4;
    self->extra[0].base = source->data[2];
    self->extra[1].step = source->strides[10] / 4;
    self->extra[1].base = source->data[10];
    self->extra[2].step = source->strides[8] / 4;
    self->extra[2].base = source->data[8];
    self->extra[3].step = source->strides[16] / 4;
    self->extra[3].base = source->data[16];
    if (includeLast)
    {
        self->extra[4].step = source->strides[24] / 4;
        self->extra[4].base = source->data[24];
    }
    else
    {
        self->extra[4].step = 0;
        self->extra[4].base = nullptr;
    }
}
