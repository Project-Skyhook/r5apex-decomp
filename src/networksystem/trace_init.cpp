// Source Engine networksystem: initializes network trace state.
#include <intrin.h>
#include "tier0/platform.h"

namespace NetTrace
{
struct Vector { float x, y, z; };
struct AlignedVector
{
    float x, y, z, w;
    FORCEINLINE void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
        w = 0;
    }
};
struct Trace
{
    AlignedVector start, end, normal;
    float fraction;
    int contents;
    bool allSolid, startSolid;
};
extern "C" Vector g_Zero_167215060;
}
using namespace NetTrace;

// @decomp va=0x1403185c0 symbol=InitNetTrace_1403185C0 status=cleaned name=InitNetTrace subsys=network
extern "C" DECOMP_NOINLINE void InitNetTrace_1403185C0(const Vector& start, const Vector& delta, Trace* trace)
{
    trace->start.Set(start.x, start.y, start.z);
    trace->end.Set(start.x, start.y, start.z);
    trace->end.x += delta.x;
    trace->end.y += delta.y;
    trace->end.z += delta.z;
    _ReadWriteBarrier();
    trace->allSolid = trace->startSolid = false;
    trace->fraction = 1.0f;
    trace->contents = 0;
    trace->normal.x = g_Zero_167215060.x;
    trace->normal.y = g_Zero_167215060.y;
    trace->normal.z = g_Zero_167215060.z;
    trace->normal.w = 0;
}
