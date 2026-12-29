#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_1407D2040(void*, u64, u64, u64);

// @decomp va=0x1407d2030 symbol=Dispatch_1407D2030 status=cleaned name=Anim_ForwardDispatchA subsys=animation
extern "C" DECOMP_NOINLINE u64 Dispatch_1407D2030(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1407D2040(self, arg2, arg3, arg4);
}

extern "C" u64 DispatchTarget_1407E1810(void*, u64, u64, u64);

// @decomp va=0x1407e1900 symbol=Dispatch_1407E1900 status=cleaned name=Anim_ForwardDispatchB subsys=animation
extern "C" DECOMP_NOINLINE u64 Dispatch_1407E1900(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1407E1810(self, arg2, arg3, arg4);
}

extern "C" u64 ForwardTo_1407E0950(u64, u64, u64);

// @decomp va=0x1407df5f0 symbol=ForwardArgs_7DF5F0 status=cleaned name=Anim_ForwardArgsZeroThird subsys=animation
extern "C" DECOMP_NOINLINE u64 ForwardArgs_7DF5F0(u64 a, u64 b, u64, u64)
{
    return ForwardTo_1407E0950(a, b, 0);
}
