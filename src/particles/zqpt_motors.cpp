// Particles/physics: initializes joint motor range entries.
#include "tier0/platform.h"
#include <cstring>

namespace JointMotors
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

    FORCEINLINE void Init(Source* source, float infinity)
    {
        minimum = -infinity;
        maximum = infinity;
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

struct Joint
{
    Source* source;
    u8 pad08[0x28];
    u32 flags;
    u8 pad34[0x6c];
    Block anchors[2], axes[2];
    u64 alignment;
    u8 reserved[8];
    Block referenceAxes[2];
    Range range[2];
    u32 erp, cfm;
};

}
using namespace JointMotors;

// @decomp va=0x140f74c10 symbol=InitJointMotors_140F74C10 status=cleaned name=InitJointMotors subsys=particles
extern "C" DECOMP_NOINLINE void InitJointMotors_140F74C10(Joint* self)
{
    const float infinity = Infinity_14172C0E8;
    self->anchors[0].Clear();
    self->anchors[1].Clear();
    self->axes[0].Clear();
    self->axes[0].values[0] = 1.0f;
    self->axes[1].Clear();
    self->axes[1].values[1] = 1.0f;
    self->alignment = 0;
    self->referenceAxes[0].Clear();
    self->referenceAxes[0].values[0] = 1.0f;
    self->referenceAxes[1].Clear();
    self->referenceAxes[1].values[1] = 1.0f;
    self->range[0].Init(self->source, infinity);
    self->range[1].Init(self->source, infinity);
    self->erp = self->source->start;
    u32 cfm = self->source->end;
    self->flags |= 4;
    self->cfm = cfm;
}
