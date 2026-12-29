#include "tier0/platform.h"

namespace W14CA1_Batch5
{

extern "C" void SubCall_1405F9AB0(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace W14CA1_Batch5

using namespace W14CA1_Batch5;

// @decomp va=0x140611970 symbol=sub_140611970 status=matched name=sub_140611970 subsys=client_entities
extern "C" DECOMP_NOINLINE bool sub_140611970(u8* pThis)
{
    if ((pThis[0x18c] & 1) == 0 && (pThis[0x190] & 1) != 0)
        return true;
    return false;
}

// @decomp va=0x1405f8560 symbol=shared_vfunc_5f8560_1405F8560 status=matched name=shared_vfunc_5f8560 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_5f8560_1405F8560(u8* pThis)
{
    if (pThis[0xff0] && *(s32*)(pThis + 0xf2c) != -1)
        SubCall_1405F9AB0(pThis);
}

// @decomp va=0x140619bf0 symbol=sub_140619bf0 status=matched name=sub_140619bf0 subsys=client_entities
extern "C" DECOMP_NOINLINE void sub_140619bf0(u8* pThis, u32 nFlag, bool bSet)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    if (bSet)
        *(u32*)(pThis + 0x31c) |= nFlag;
    else
        *(u32*)(pThis + 0x31c) &= ~nFlag;
}
