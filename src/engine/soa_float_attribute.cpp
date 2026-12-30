#include "tier0/memalloc.h"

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

FORCEINLINE byte* AllocateAligned(size_t size)
{
    void* base = MemAlloc_Get()->AllocImpl(size + 23);
    if (!base)
        return nullptr;
    byte* data = reinterpret_cast<byte*>((uintptr_t(base) + 23) & ~uintptr_t(15));
    reinterpret_cast<void**>(data)[-1] = base;
    return data;
}
}

extern "C" size_t AttributeSize_14047F670(Attributes*, int);

// @decomp va=0x14047f460 symbol=AddFloatAttribute status=cleaned name=CSOAContainer__AddFloatAttribute subsys=engine_core
extern "C" DECOMP_NOINLINE void AddFloatAttribute(Attributes* c, int i)
{
    if (!c->storage)
    {
        c->mask |= 1 << i;
        c->type[i] = 0;
        return;
    }
    if (c->type[i] == -1)
    {
        c->type[i] = 0;
        c->mask |= 1 << i;
        c->step[i] = 4;
        c->row[i] = c->step[i] * c->stride;
        c->slice[i] = c->row[i] * c->height;
        c->extra[i] = AllocateAligned(AttributeSize_14047F670(c, i));
        c->data[i] = c->extra[i];
    }
}
