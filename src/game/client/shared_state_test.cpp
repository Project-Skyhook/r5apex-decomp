#include "tier0/platform.h"

// @decomp va=0x1405f4cb0 symbol=Shared_vfunc5F4CB0_1405F4CB0 status=cleaned name=shared_vfunc_5f4cb0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Shared_vfunc5F4CB0_1405F4CB0(u8* self)
{
    if (self[0xff0]) return true;
    int state = self[0x452];
    if (state == 1 || state >= 5)
    {
        if (state != 5) return true;
    }
    return false;
}
