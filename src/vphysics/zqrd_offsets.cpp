// Physics (QHull): emits offset line geometry relative to a facet plane.
#include "tier0/platform.h"

namespace
{
struct Color
{
    double r, g, b;
};
extern "C" void DrawOffset_140570B10(void*, const double*, void*, const double*, double, const Color*);
}

// @decomp va=0x140570c00 symbol=DrawOffsets_140570C00 status=cleaned name=DrawOffsets subsys=physics
extern "C" DECOMP_NOINLINE void DrawOffsets_140570C00(void* output, const double* point, void* plane, const double* origin, double offset)
{
    const Color red = {1.0, 0.0, 0.0};
    const Color yellow = {1.0, 1.0, 0.0};
    DrawOffset_140570B10(output, point, plane, origin, offset, &red);
    DrawOffset_140570B10(output, point, plane, origin, -offset, &yellow);
}
