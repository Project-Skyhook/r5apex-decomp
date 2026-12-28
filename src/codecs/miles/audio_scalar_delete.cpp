// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_141067E10(void* self);
extern "C" void DestroyObject_1410686B0(void* self);

// @decomp va=0x141067800 symbol=SQClass_ScalarDelete_141067800 status=cleaned name=SQClass::ScalarDeletingDestructor subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQClass_ScalarDelete_141067800(void* self, unsigned flags)
{
    DestroyObject_141067E10(self);
    if (flags & 1)
        SizedDelete(self, 0xD0);
    return self;
}

// @decomp va=0x141067bd0 symbol=SQInstance_ScalarDelete_141067BD0 status=cleaned name=SQInstance::ScalarDeletingDestructor subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void* SQInstance_ScalarDelete_141067BD0(void* self, unsigned flags)
{
    DestroyObject_1410686B0(self);
    if (flags & 1)
        SizedDelete(self, 0x78);
    return self;
}
