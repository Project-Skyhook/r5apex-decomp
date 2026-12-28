// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140F1B300(void* self);

// @decomp va=0x140f1b2c0 symbol=CAI_Network_ScalarDelete_140F1B2C0 status=cleaned name=CAI_Network::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Network_ScalarDelete_140F1B2C0(void* self, unsigned flags)
{
    DestroyObject_140F1B300(self);
    if (flags & 1)
        SizedDelete(self, 0x1460);
    return self;
}
