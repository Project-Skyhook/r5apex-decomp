#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RenderMaterialContext
{
    u8 padding[0x120];
    void* material;
    u16 flags;
};
extern "C" void* g_DefaultMaterial_14C1DF3A8;
extern "C" bool g_UpdateBoundMaterial_14D3F143C;
extern "C" void BindMaterialResource_14040BE10(void*, u16);

}

// @decomp va=0x1403d3650 symbol=BindRenderMaterial_1403D3650 status=cleaned name=CMatRenderContext::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE void BindRenderMaterial_1403D3650(RenderMaterialContext* __restrict context, void* material, u16 flags)
{
    void* defaultMaterialInput = g_DefaultMaterial_14C1DF3A8;
    u64 defaultMaterialBits;
    _addcarry_u64(0, reinterpret_cast<u64>(defaultMaterialInput), 0, &defaultMaterialBits);
    void* defaultMaterial = reinterpret_cast<void*>(defaultMaterialBits);
    context->flags = flags;
    void* selected = material ? material : defaultMaterial;
    const bool update = g_UpdateBoundMaterial_14D3F143C;
    context->material = selected;
    if (update && selected != defaultMaterial)
        BindMaterialResource_14040BE10(material, flags);
}
