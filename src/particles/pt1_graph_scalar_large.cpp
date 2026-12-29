// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: C_OP_GraphScalar::vfunc_1 (GraphScalar_InitParams) implementation.
#include "tier0/platform.h"

namespace
{
struct Point
{
    float time;
    float value;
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
    byte options[4];
    float minimum, maximum;
    int count;
    byte curve[0x10c];
    void* sample;
};

extern "C" const char Empty_141324120[];
extern "C" void* Samplers_14131AD40[];
extern "C" void CompileGraph_140AF0500(void*, const char*, int*, Point*, int*, float, float, bool);
}

// @decomp va=0x140acfc50 symbol=GraphScalar_InitParams_140ACFC50 status=cleaned name=C_OP_GraphScalar::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void GraphScalar_InitParams_140ACFC50(Graph* op, const Definition* def)
{
    op->count = 16;
    while (op->count != 1 && op->points[op->count - 1].time == 0)
        --op->count;

    Point points[16];
    for (u32 i = 0; i < op->count; ++i)
    {
        points[i].time = op->points[i].time;
        points[i].value = op->points[i].value;
    }
    const char* name = Empty_141324120;
    if (def->length)
        name = def->name;
    CompileGraph_140AF0500(op->curve, name, &op->count,
        points, &op->interpolation, op->minimum, op->maximum, op->loop);
    op->sample = Samplers_14131AD40[op->mode + (op->invert ? 5 : 0)];
}
