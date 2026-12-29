#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_1409736D0(void*, u64, u64, u64);

// @decomp va=0x14097e1f0 symbol=Dispatch_14097E1F0 status=cleaned name=GameUI::DispatchForward4 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u64 Dispatch_14097E1F0(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1409736D0(self, arg2, arg3, arg4);
}

extern "C" u64 ForwardTo_14098FC20(u64, u64);

// @decomp va=0x1409908a0 symbol=ForwardArgs_9908A0 status=cleaned name=GameUI::ForwardSelf subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u64 ForwardArgs_9908A0(u64 a, u64, u64, u64)
{
    return ForwardTo_14098FC20(a, a);
}
