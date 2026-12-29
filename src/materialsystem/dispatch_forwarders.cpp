#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_140439490(void*, u64, u64, u64);

// @decomp va=0x140439640 symbol=Dispatch_140439640 status=cleaned name=MaterialSystem::DispatchForward4 subsys=rendering
extern "C" DECOMP_NOINLINE u64 Dispatch_140439640(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_140439490(self, arg2, arg3, arg4);
}
