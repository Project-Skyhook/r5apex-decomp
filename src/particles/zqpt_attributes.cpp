// Particles: copies particle attribute slots between indices.
#include "tier0/platform.h"

namespace
{
struct AttributeSet
{
    float* fields[25];
    size_t stride[25];
};
}

// @decomp va=0x140f4e6c0 symbol=CopyParticleAttributes_140F4E6C0 status=cleaned name=CopyParticleAttributes subsys=particles
extern "C" DECOMP_NOINLINE void CopyParticleAttributes_140F4E6C0(AttributeSet* self, int from, int to)
{
    for (unsigned i = 0; i < 25; ++i)
    {
        switch (self->stride[i])
        {
        case 4:
            self->fields[i][to] = self->fields[i][from];
            break;
        case 12:
        {
            int src = (from >> 2) * 12 + (from & 3);
            int dst = (to >> 2) * 12 + (to & 3);
            self->fields[i][dst] = self->fields[i][src];
            self->fields[i][dst + 4] = self->fields[i][src + 4];
            self->fields[i][dst + 8] = self->fields[i][src + 8];
            break;
        }
        }
    }
}
