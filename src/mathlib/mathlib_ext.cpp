// Source Engine mathlib: CSOAContainer__ConstantMemorySize implementation.
#include "tier0/platform.h"

namespace
{
struct Attributes
{
    int width, height, depth, stride, quads;
    byte* storage;
    byte* data[32];
    int type[32];
    size_t step[32], row[32], slice[32];
    unsigned mask;
    byte* constants;
    byte* extra[32];
};

}

extern "C" const size_t g_FieldSizes_141314520[];

static FORCEINLINE size_t AttributeBytes(Attributes* c, int i)
{
    int t = c->type[i];
    if (t == -1)
        return 0;
    size_t bytes = g_FieldSizes_141314520[t];
    if (c->mask & (1u << i))
        bytes *= size_t(c->stride) * c->height * c->depth;
    else
        bytes *= 4;
    return bytes;
}

// @decomp va=0x14047f8d0 symbol=SOA_ConstantSize status=cleaned name=CSOAContainer__ConstantMemorySize subsys=engine_core
extern "C" DECOMP_NOINLINE size_t SOA_ConstantSize(Attributes* c)
{
    size_t total = 0;
    for (int i = 0; i < 32; ++i)
        if (c->type[i] != -1 && !(c->mask & (1u << i)))
            total += AttributeBytes(c, i);
    return total;
}
