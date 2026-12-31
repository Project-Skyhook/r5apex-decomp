#include <intrin.h>
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct Renderable;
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
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[32];
        void (*ReleaseInstance)(MaterialSystem*, unsigned);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B330;
extern "C" void UnlinkInstance_14026B6B0(Instance**, unsigned);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140244df0 symbol=DestroyModelInstance_140244DF0 status=cleaned name=CModelRender::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyModelInstance_140244DF0(ModelRender* renderInput, unsigned index)
{
    ModelRender* render = PointerOps::ThroughCarry(renderInput);
    if (index == ~0u)
        return;
    g_Materials_14D40B330->methods->ReleaseInstance(g_Materials_14D40B330, index);
    UnlinkInstance_14026B6B0(&render->entries, index);
    auto& entry = PointerOps::ThroughCarry(render->entries)[index];
    SizedDelete_14117FCF0(entry.lighting, 0x80);
    entry.lighting = nullptr;
    entry.next = render->firstFree;
    render->firstFree = index;
}
