#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Attributes
{
    float* data[25];
    size_t stride[25];

    FORCEINLINE float* At(int field, int index)
    {
        return data[field] + (index / 4) * stride[field] + (index & 3);
    }
};
struct Collection
{
    byte reserved[0x220];
    u32 initialMask;
    Attributes current;
    Attributes initial;
};
static_assert(offsetof(Collection, initial) == 0x3b8, "Initial attributes");
}

// @decomp va=0x140b175d0 symbol=SaveInitialAttributes status=cleaned name=CParticleCollection::SaveInitialAttributes subsys=particles
extern "C" DECOMP_NOINLINE void SaveInitialAttributes(Collection* self, int first, int count)
{
    if (!self->initialMask)
        return;
    for (int i = first; i < first + count; ++i)
    {
        for (int field = 0; field < 25; ++field)
        {
            if (!(self->initialMask & (1u << field)))
                continue;
            const float* src = self->current.At(field, i);
            float* dst = self->initial.At(field, i);
            dst[0] = src[0];
            // Vector components occupy consecutive groups of four particles.
            if (self->current.stride[field] == 12)
            {
                dst[4] = src[4];
                dst[8] = src[8];
            }
        }
    }
}
