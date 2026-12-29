// Source Engine engine: CModelRender::SetInstanceRenderable implementation.
#include "tier0/platform.h"

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(Renderable*);
    }* methods;
};
struct Instance
{
    Renderable* renderable;
    const void* model;
    void* lighting;
    unsigned previous, next;
};
struct ModelRender
{
    void* methods;
    Instance* entries;
    byte padding[0x18];
    unsigned firstFree;
};
}

// @decomp va=0x140244e60 symbol=SetInstanceRenderable_140244E60 status=cleaned name=CModelRender::SetInstanceRenderable subsys=engine_core
extern "C" DECOMP_NOINLINE bool SetInstanceRenderable_140244E60(ModelRender* render, unsigned index, Renderable* renderable)
{
    if (index == ~0u || !renderable)
        return false;
    Instance& entry = render->entries[index];
    if (entry.model != renderable->methods->GetModel(renderable))
        return false;
    entry.renderable = renderable;
    return true;
}
