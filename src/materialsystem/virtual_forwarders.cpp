// Queued render context and VTF texture virtual call forwarders
#include "tier0/platform.h"

namespace
{
// Forward the three integer argument registers unchanged. The concrete
// method signatures depend on the interface implementation.
struct VirtualObject
{
    using Method = u64 (*)(VirtualObject*, u64, u64, u64);
    const Method* methods;
};
}

// @decomp va=0x1403d2b60 symbol=CMatQueuedRenderContext_Forward_1403D2B60 status=cleaned name=CMatQueuedRenderContext::vfunc_200 subsys=rendering
extern "C" DECOMP_NOINLINE u64 CMatQueuedRenderContext_Forward_1403D2B60(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[202](self, arg1, arg2, arg3);
}

// @decomp va=0x1405a42a0 symbol=CVTFTexture_Forward_1405A42A0 status=cleaned name=CVTFTexture::vfunc_45 subsys=physics
extern "C" DECOMP_NOINLINE u64 CVTFTexture_Forward_1405A42A0(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[31](self, arg1, arg2, arg3);
}
