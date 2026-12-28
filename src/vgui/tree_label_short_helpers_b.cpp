// @decomp-flags /Od
#include "tier0/platform.h"

extern "C" void* AssignProperty_1401E0850(void*, const u32*);

// @decomp va=0x1404f0090 symbol=TreeLabel_Set4F4 status=matched name=sub_1404f0090 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* TreeLabel_Set4F4(u8* label, const u32* value)
{
    return AssignProperty_1401E0850(label + 0x4f4, value);
}

// @decomp va=0x1404f00c0 symbol=TreeLabel_Set4F0 status=matched name=sub_1404f00c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* TreeLabel_Set4F0(u8* label, const u32* value)
{
    return AssignProperty_1401E0850(label + 0x4f0, value);
}

// @decomp va=0x1404f00f0 symbol=TreeLabel_Set4F8 status=matched name=sub_1404f00f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* TreeLabel_Set4F8(u8* label, const u32* value)
{
    return AssignProperty_1401E0850(label + 0x4f8, value);
}
