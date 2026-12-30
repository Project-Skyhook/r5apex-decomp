#include "tier0/pointer_bits.h"

namespace
{
struct SampleGrid
{
    float (*data)[4];
    unsigned size;

    FORCEINLINE unsigned Index(unsigned x, unsigned y, unsigned z) const
    {
        return (x * size + z) * size + y;
    }
};

struct SampleGrids
{
    SampleGrid* source;
    SampleGrid* target;
};
}

// @decomp va=0x1401fc990 size=39 symbol=WriteGridSample status=cleaned
extern "C" DECOMP_NOINLINE void WriteGridSample(unsigned xInput, unsigned y, unsigned z, const float* value, SampleGrids* grids)
{
    unsigned x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(xInput));
    x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(x));
    auto grid = grids->target;
    _mm_storeu_ps(PointerOps::ThroughSimd(grid->data)[grid->Index(x, y, z)], _mm_loadu_ps(value));
}
