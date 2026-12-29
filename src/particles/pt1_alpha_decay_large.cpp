// Source Engine particles: C_OP_AlphaDecay::vfunc_14 (AlphaDecay_Operate) implementation.
#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>

namespace
{
struct AlphaDecay
{
    byte base[0x70];
    float threshold;
};

struct Collection
{
    byte reserved[0x4C];
    int blocks;
    byte storage[0x228 - 0x50];
    const __m128* attributes[25];
    size_t stride[25];
    byte extra[0x72C - 0x3B8];
    int killCount;
    u32* killList;

    void Kill(int i)
    {
        killList[killCount] = i & 0xFFFFFF;
        ++killCount;
    }
};
}

// @decomp va=0x140ad3f00 symbol=AlphaDecay_Operate_140AD3F00 status=cleaned name=C_OP_AlphaDecay::vfunc_14 subsys=particles
extern "C" DECOMP_NOINLINE void AlphaDecay_Operate_140AD3F00(AlphaDecay* op, Collection* particles)
{
    int count = particles->blocks << 2;
    __m128 threshold = _mm_set1_ps(op->threshold + FLT_EPSILON);
    const __m128* alpha = particles->attributes[7];
    const __m128* secondary = particles->attributes[16];
    size_t step = particles->stride[7] / 4;
    size_t secondaryStep = particles->stride[16] / 4;
    for (int i = 0; i < count; i += 4)
    {
        __m128 combined = _mm_mul_ps(_mm_loadu_ps(reinterpret_cast<const float*>(alpha)), *secondary);
        int mask = _mm_movemask_ps(_mm_cmple_ps(combined, threshold));
        if (mask)
        {
            if (mask & 1) particles->Kill(i);
            if (mask & 2) particles->Kill(i + 1);
            if (mask & 4) particles->Kill(i + 2);
            if (mask & 8) particles->Kill(i + 3);
        }
        alpha += step;
        secondary += secondaryStep;
    }
}
