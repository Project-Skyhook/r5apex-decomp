// Server AI behavior flag toggle, pass-through, and bitmask clear helpers.
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140e816a0 symbol=CAI_FollowBehavior_vfunc_8_E816A0 status=cleaned name=CAI_FollowBehavior::EnableFlag49 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_FollowBehavior_vfunc_8_E816A0(u8* p)
{
    p[0x49] = 1;
    return true;
}

// @decomp va=0x140e816b0 symbol=CAI_FollowBehavior_vfunc_9_E816B0 status=cleaned name=CAI_FollowBehavior::ClearFlag49 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_FollowBehavior_vfunc_9_E816B0(u8* p)
{
    p[0x49] = 0;
    return true;
}

// @decomp va=0x140e816c0 symbol=shared_vfunc_e816c0_E816C0 status=cleaned name=AI_PassThroughInt subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int shared_vfunc_e816c0_E816C0(void*, void*, int value)
{
    return value;
}

// @decomp va=0x140ec01c0 symbol=FieldOp_EC01C0 status=cleaned name=AI_ClearFlagMask subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void FieldOp_EC01C0(u32* p, u32 mask)
{
    p[0x5bfc/4] &= ~mask;
}
