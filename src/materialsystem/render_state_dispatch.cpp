// @decomp-flags /d2ssa-sdsu-trees- /d2scheduler-
#include "tier0/platform.h"

struct RenderDispatchObject
{
    using Method = void (*)(RenderDispatchObject*);
    Method* methods;
    u8 reserved[0x68];
    u32 depth;
};

extern "C" u8 g_MaterialSystem_14187AA40;

// @decomp va=0x1403d1fa0 symbol=RenderDispatch_1403D1FA0 status=cleaned name=CMatRenderContext::vfunc_174 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D1FA0(void*)
{
    auto* self = reinterpret_cast<RenderDispatchObject*>(&g_MaterialSystem_14187AA40);
    self->methods[8](self);
}

// @decomp va=0x1403d2da0 symbol=RenderDispatch_1403D2DA0 status=cleaned name=CMatRenderContextBase::vfunc_144 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDispatch_1403D2DA0(RenderDispatchObject* self)
{
    --self->depth;
    self->methods[204](self);
}
