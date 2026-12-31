#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <cstring>

namespace AngularMotor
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

    FORCEINLINE void ResetStateFields(Source* source)
    {
        current = source->end;
        start = source->start;
        end = source->end;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
    }

    FORCEINLINE void InitFirst(Source* source, float infinity)
    {
        offset = size = 0;
        scale = 1.0f;
        maximum = infinity;
        minimum = -infinity;
        ResetStateFields(source);
    }

    FORCEINLINE void InitComponent(Source* source, float infinity)
    {
        offset = size = 0;
        static_cast<volatile float&>(minimum) = -infinity;
        maximum = infinity;
        scale = 1.0f;
        ResetStateFields(source);
    }
};

struct Block
{
    u64 bits[2];

    FORCEINLINE void Clear()
    {
        std::memset(&bits[0], 0, sizeof(bits[0]));
        std::memset(&bits[1], 0, sizeof(bits[1]));
    }
};
#pragma pack(pop)
static_assert(sizeof(Range) == 0x2c, "Particle range stride");
}
using namespace AngularMotor;

struct AngularMotorState
{
    Source* source;
    u8 reserved[0x90];
    u32 mode;
    u32 axisCount;
    u32 relative[3];
    u32 padding;
    Block axes[3];
    Range range[3];
    u32 angles[3];
    Block reference[2];
};

// @decomp va=0x140f75b60 symbol=InitAngularMotor_140F75B60 status=cleaned name=InitAngularMotor subsys=particles
extern "C" DECOMP_NOINLINE void InitAngularMotor_140F75B60(AngularMotorState* selfInput)
{
    auto* self = PointerOps::ThroughSimd(selfInput);
    const float infinity = Infinity_14172C0E8;
    _ReadBarrier();
    self->mode = 0;
    self->axisCount = 0;
    self->relative[0] = 0;
    self->axes[0].Clear();
    self->range[0].InitFirst(self->source, infinity);
    self->angles[0] = 0;
    self->relative[1] = 0;
    self->axes[1].Clear();
    self->range[1].InitComponent(self->source, infinity);
    self->angles[1] = 0;
    self->relative[2] = 0;
    self->axes[2].Clear();
    self->range[2].InitComponent(self->source, infinity);
    self->angles[2] = 0;
    self->reference[0].Clear();
    self->reference[1].Clear();
}
