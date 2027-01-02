#include "mathlib/vector.h"

namespace {
struct alignas(16) Segment {
    Vector start;
    float startW;
    Vector end;
    u32 endFlags;
};
struct alignas(16) Sweep {
    Segment segment;
    Vector extents;
    float radius;
};
static_assert(sizeof(Sweep) == 48, "Sweep size");
extern "C" void TraceSweep_1402EB6F0(void* self, Sweep* sweep);
}
// @decomp va=0x1402ebc70 symbol=TraceSegment_1402EBC70 status=cleaned name=TraceSegment subsys=vphysics
extern "C" DECOMP_NOINLINE void TraceSegment_1402EBC70(void* self, const Segment* segment)
{
    Sweep query;
    query.segment = *segment;
    query.segment.endFlags = 0x3f800001u;
    query.extents = Vector{0.0f, 0.0f, 0.0f};
    query.radius = 0.0f;
    TraceSweep_1402EB6F0(self, &query);
}
