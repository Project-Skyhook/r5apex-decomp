// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: C_OP_GraphVector::vfunc_1 (GraphVector_InitParams) implementation.
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Point
{
    float time;
    Vector value;
};

struct Definition
{
    byte reserved[0x1E8];
    const char* name;
    byte storage[16];
    size_t length;
};

struct Graph
{
    byte base[0x70];
    Point points[16];
    bool loop;
    int interpolation;
    bool invert;
    int input;
    int mode;
    byte options[8];
    Vector minimum, maximum;
    int count;
    byte curve[0x238];
    void* sample;
};

extern "C" const char Empty_141324120[];
extern "C" void* Samplers_14131ACF0[];
extern "C" void CompileGraph_140AEC550(void*, const char*, int*, Point*, int*, const Vector&, const Vector&, bool);
}

// @decomp va=0x140acfa30 symbol=GraphVector_InitParams_140ACFA30 status=cleaned name=C_OP_GraphVector::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void GraphVector_InitParams_140ACFA30(Graph* op, const Definition* def)
{
    op->count = 16;
    while (op->count != 1 && op->points[op->count - 1].time == 0)
        --op->count;

    Point points[16];
    for (u32 i = 0; i < op->count; ++i)
    {
        points[i].time = op->points[i].time;
        points[i].value.x = op->points[i].value.x;
        points[i].value.y = op->points[i].value.y;
        points[i].value.z = op->points[i].value.z;
    }
    const char* name = Empty_141324120;
    Vector maximum = op->maximum;
    Vector minimum = op->minimum;
    if (def->length)
        name = def->name;
    CompileGraph_140AEC550(op->curve, name, &op->count,
        points, &op->interpolation, minimum, maximum, op->loop);
    op->sample = Samplers_14131ACF0[op->mode + (op->invert ? 5 : 0)];
}
