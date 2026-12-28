#include "tier0/platform.h"

#include "mathlib/vector.h"
struct CSeqEntity;
struct C_BaseAnimatingStudio;

extern "C" Vector* BaseAnimating_GetAttachmentAxis(CSeqEntity* self, s32 index, s32 axis); // 0x1407c4bc0
extern "C" s32 BaseAnimating_LookupActivityByName(C_BaseAnimatingStudio* self, const char* name); // 0x1407c4cb0
extern "C" void Sub_1407DC660(void* self, void* value); // 0x1407dc660

// @decomp va=0x1407c4c80 symbol=Method_GetAttachmentAxis_1407C4C80 status=cleaned name=sub_1407c4c80 subsys=animation
extern "C" DECOMP_NOINLINE Vector* Method_GetAttachmentAxis_1407C4C80(CSeqEntity* self, s32 index)
{
    return BaseAnimating_GetAttachmentAxis(self, index, 0);
}

// @decomp va=0x1407c4d10 symbol=Method_LookupActivity_1407C4D10 status=cleaned name=sub_1407c4d10 subsys=animation
extern "C" DECOMP_NOINLINE s32 Method_LookupActivity_1407C4D10(C_BaseAnimatingStudio* self, const char* name)
{
    return BaseAnimating_LookupActivityByName(self, name);
}

// @decomp va=0x1407dca00 symbol=Method_Forward_1407DCA00 status=cleaned name=sub_1407dca00 subsys=animation
extern "C" DECOMP_NOINLINE void Method_Forward_1407DCA00(void* self)
{
    Sub_1407DC660(self, nullptr);
}
