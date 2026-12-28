// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_14109A5F0(void* self);

// @decomp va=0x14108dd40 symbol=SQVM_ScalarDelete_14108DD40 status=cleaned name=SQVM::ScalarDeletingDestructor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* SQVM_ScalarDelete_14108DD40(void* self, unsigned flags)
{
    DestroyObject_14109A5F0(self);
    if (flags & 1)
        SizedDelete(self, 0x160);
    return self;
}
