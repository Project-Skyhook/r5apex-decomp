// Server AI navigation float field setters.
#include "tier0/platform.h"
#include <cfloat>

extern "C" void SetMotorValue_140EEF1D0(void*, float);

// @decomp va=0x140e81390 symbol=SetFloatField_140E81390 status=cleaned name=SetFloatField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetFloatField_140E81390(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x5EB0) = value;
}

// @decomp va=0x140e85d40 symbol=GetFloatConstant_140E85D40 status=cleaned name=CAI_FollowBehavior::vfunc_15 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float GetFloatConstant_140E85D40()
{
    return FLT_MAX;
}

// @decomp va=0x140ea2b50 symbol=SetFloatField_140EA2B50 status=cleaned name=SetFloatField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetFloatField_140EA2B50(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x5E10) = value;
}

// @decomp va=0x140ec0430 symbol=SetFloatField_140EC0430 status=cleaned name=SetFloatField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetFloatField_140EC0430(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x5F1C) = value;
}

// @decomp va=0x140eef0c0 symbol=ResetBlendedMotor_140EEF0C0 status=cleaned name=CAI_BlendedMotor::vfunc_13 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetBlendedMotor_140EEF0C0(void* self)
{
    SetMotorValue_140EEF1D0(self, 0.0f);
}
