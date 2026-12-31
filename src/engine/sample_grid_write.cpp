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

// @decomp va=0x1401fc960 symbol=ReadGridSample status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE __m128 ReadGridSample(void*, unsigned x, unsigned y, unsigned z, SampleGrids* grids)
{
    auto* grid = grids->source;
    y = _mm_cvtsi128_si32(_mm_cvtsi32_si128(y));
    unsigned width = static_cast<volatile unsigned&>(grid->size);
    auto* data = PointerOps::ThroughSimd(grid->data);
    const unsigned i = (width * x + z) * grid->size + y;
    return _mm_loadu_ps(data[i]);
}

// @decomp va=0x1401fc990 size=39 symbol=WriteGridSample status=cleaned
extern "C" DECOMP_NOINLINE void WriteGridSample(unsigned xInput, unsigned y, unsigned z, const float* value, SampleGrids* grids)
{
    unsigned x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(xInput));
    x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(x));
    auto grid = grids->target;
    _mm_storeu_ps(PointerOps::ThroughSimd(grid->data)[grid->Index(x, y, z)], _mm_loadu_ps(value));
}
