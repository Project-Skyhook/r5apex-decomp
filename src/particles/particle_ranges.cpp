#include "tier0/platform.h"
#include <cstring>

namespace ParticleRanges
{
extern "C" const float Infinity_14172C0E8;
struct Source
{
    u8 reserved[48];
    u32 start;
    u32 end;
};

#pragma pack(push, 4)
struct Range
{
    u32 offset, size;
    float minimum, maximum, scale;
    u32 current, start, end;
    u32 flags[3];

    FORCEINLINE void ResetState(Source* source)
    {
        static_cast<volatile float&>(scale) = 1.0f;
        current = source->end;
        start = source->start;
        end = source->end;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
    }

    FORCEINLINE void InitFirst(Source* source, float infinity)
    {
        minimum = -infinity;
        static_cast<volatile float&>(maximum) = infinity;
        *reinterpret_cast<volatile u64*>(&offset) = 0;
        ResetState(source);
    }

    FORCEINLINE void InitComponent(Source* source, float infinity)
    {
        offset = size = 0;
        static_cast<volatile float&>(minimum) = -infinity;
        maximum = infinity;
        ResetState(source);
    }

    FORCEINLINE void Init(Source* source, float infinity, bool resetSpan = true)
    {
        minimum = -infinity;
        maximum = infinity;
        if (resetSpan)
            offset = size = 0;
        ResetState(source);
    }
};

struct Block
{
    union
    {
        u64 bits[2];
        float values[4];
    };

    FORCEINLINE void Clear()
    {
        std::memset(&bits[0], 0, sizeof(bits[0]));
        std::memset(&bits[1], 0, sizeof(bits[1]));
    }
};
#pragma pack(pop)
static_assert(sizeof(Range) == 0x2c, "Particle range stride");
}
using namespace ParticleRanges;

struct ParticleState_140F740D0
{
    Source* source;
    u8 reserved[0x98];
    Block block[3];
    Range range[1];
};

// @decomp va=0x140f740d0 symbol=ParticleRanges_Init_140F740D0 status=cleaned name=sub_140f740d0 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleRanges_Init_140F740D0(ParticleState_140F740D0* self)
{
    const float infinity = Infinity_14172C0E8;
    self->block[0].Clear();
    self->block[0].values[0] = 1.0f;
    self->block[1].Clear();
    self->block[2].Clear();
    self->range[0].Init(self->source, infinity);
}

struct ParticleState_140F75160
{
    Source* source;
    u8 reserved[0x98];
    Block block[6];
    Range range[2];
};

// @decomp va=0x140f75160 symbol=ParticleRanges_Init_140F75160 status=cleaned name=sub_140f75160 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleRanges_Init_140F75160(ParticleState_140F75160* self)
{
    const float infinity = Infinity_14172C0E8;
    self->block[0].Clear();
    self->block[1].Clear();
    self->block[2].Clear();
    self->block[2].values[0] = 1.0f;
    self->block[3].Clear();
    self->block[3].values[1] = 1.0f;
    self->block[4].Clear();
    self->block[5].Clear();
    self->range[0].Init(self->source, infinity);
    self->range[1].Init(self->source, infinity);
}

struct ParticleState_140F76C00
{
    Source* source;
    u8 reserved[0x90];
    u32 state;
    u8 padding[20];
    Block block[4];
    Range range[3];
};

// @decomp va=0x140f76c00 symbol=ParticleRanges_Init_140F76C00 status=cleaned name=sub_140f76c00 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleRanges_Init_140F76C00(ParticleState_140F76C00* self)
{
    const float infinity = Infinity_14172C0E8;
    self->state = 0;
    self->block[0].Clear();
    self->range[0].InitFirst(self->source, infinity);
    self->block[1].Clear();
    self->range[1].InitComponent(self->source, infinity);
    self->block[2].Clear();
    self->range[2].InitComponent(self->source, infinity);
    self->block[3].Clear();
}
