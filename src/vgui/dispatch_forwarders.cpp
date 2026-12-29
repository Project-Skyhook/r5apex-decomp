#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_1404C3930(void*, u64, u64, u64);

// @decomp va=0x1404a8030 symbol=Dispatch_1404A8030 status=cleaned name=VGui::DispatchForward4_A subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Dispatch_1404A8030(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1404C3930(self, arg2, arg3, arg4);
}

extern "C" u64 DispatchTarget_1404C4590(void*, u64, u64, u64);

// @decomp va=0x1404b3770 symbol=Dispatch_1404B3770 status=cleaned name=VGui::DispatchForward4_B subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Dispatch_1404B3770(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1404C4590(self, arg2, arg3, arg4);
}

extern "C" u64 DispatchTarget_1404DBB90(void*, u64, u64, u64);

// @decomp va=0x1404dfc20 symbol=Dispatch_1404DFC20 status=cleaned name=vgui::RichText::vfunc_294 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Dispatch_1404DFC20(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_1404DBB90(self, arg2, arg3, arg4);
}

extern "C" u64 ForwardTo_14048ECF0(u64, u64, u64, u64);

// @decomp va=0x14049f220 symbol=ForwardArgs_49F220 status=cleaned name=VGui::ForwardMember0x280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 ForwardArgs_49F220(u64 a, u64 b, u64 c, u64 d)
{
    return ForwardTo_14048ECF0(*reinterpret_cast<u64*>(a + 0x280), b, c, d);
}
