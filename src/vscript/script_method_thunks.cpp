// VScript method thunks for clear, type name, and vector destruction
#include "tier0/platform.h"

struct OriginVecRaw;
struct SQVM;

extern "C" const char* Sub_140B2BD50(u32 type); // 0x140b2bd50
extern "C" s32 sq_clear(SQVM* vm); // 0x1410636b0
extern "C" void Origin_SSO2_Dtor_a7c40(u8* self); // 0x1410a7c40
extern "C" void Origin_SSOVec_Dtor(OriginVecRaw* self); // 0x1410a7860

// @decomp va=0x140b1f7e0 symbol=Method_Clear_140B1F7E0 status=cleaned name=sub_140b1f7e0 subsys=particles
extern "C" DECOMP_NOINLINE s32 Method_Clear_140B1F7E0(SQVM* vm)
{
    return sq_clear(vm);
}

// @decomp va=0x140b2c2a0 symbol=Method_TypeName_140B2C2A0 status=cleaned name=Method_TypeName subsys=particles
extern "C" DECOMP_NOINLINE const char* Method_TypeName_140B2C2A0(const u32* type)
{
    return Sub_140B2BD50(*type);
}

// @decomp va=0x1410a6fb0 symbol=Method_DestroyVector_1410A6FB0 status=cleaned name=sub_1410a6fb0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Method_DestroyVector_1410A6FB0(OriginVecRaw* self)
{
    Origin_SSOVec_Dtor(self);
}

// @decomp va=0x1410bc1f0 symbol=Method_DestroyString_1410BC1F0 status=cleaned name=sub_1410bc1f0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Method_DestroyString_1410BC1F0(u8* self)
{
    Origin_SSO2_Dtor_a7c40(self);
}
