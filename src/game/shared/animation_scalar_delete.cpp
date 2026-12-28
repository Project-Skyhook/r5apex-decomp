// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140716530(void* self);
extern "C" void DestroyObject_1407ECCD0(void* self);

// @decomp va=0x1407d28b0 symbol=shared_vfunc_7d28b0_ScalarDelete_1407D28B0 status=cleaned name=shared_vfunc_7d28b0 subsys=animation
extern "C" DECOMP_NOINLINE void* shared_vfunc_7d28b0_ScalarDelete_1407D28B0(void* self, unsigned flags)
{
    DestroyObject_140716530(self);
    if (flags & 1)
        SizedDelete(self, 0xD8);
    return self;
}

// @decomp va=0x1407ecc90 symbol=CPickupList_ScalarDelete_1407ECC90 status=cleaned name=CPickupList::VectorDeletingDestructor subsys=animation
extern "C" DECOMP_NOINLINE void* CPickupList_ScalarDelete_1407ECC90(void* self, unsigned flags)
{
    DestroyObject_1407ECCD0(self);
    if (flags & 1)
        SizedDelete(self, 0x48);
    return self;
}
