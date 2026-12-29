// Server AI virtual and member argument-forwarding thunks.
#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_140EBB9B0(void*, u64, u64, u64);

// @decomp va=0x140ebbc20 symbol=Dispatch_140EBBC20 status=cleaned name=Dispatch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Dispatch_140EBBC20(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_140EBB9B0(self, arg2, arg3, arg4);
}

extern "C" u64 ForwardTo_140EFF0F0(u64, u64);

// @decomp va=0x140eff0e0 symbol=ForwardArgs_EFF0E0 status=cleaned name=CNodeEnt::ForwardArgs subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 ForwardArgs_EFF0E0(u64 a, u64, u64, u64)
{
    return ForwardTo_140EFF0F0(a, 0);
}
