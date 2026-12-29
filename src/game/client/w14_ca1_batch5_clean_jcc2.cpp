#include "tier0/platform.h"

namespace ClientEntFlags
{

extern "C" void SubCall_1405F9AB0(void* pThis);
extern "C" void Warn_1408DDB70(const char* fmt, ...);

} // namespace ClientEntFlags

using namespace ClientEntFlags;

// @decomp va=0x140611970 symbol=ClientEnt_CheckFlagBits18C_190 status=cleaned name=ClientEnt::CheckFlagBits18C_190 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClientEnt_CheckFlagBits18C_190(u8* pThis)
{
    if ((pThis[0x18c] & 1) == 0 && (pThis[0x190] & 1) != 0)
        return true;
    return false;
}

// @decomp va=0x1405f8560 symbol=ClientEnt_UpdateActiveHandleF2C status=cleaned name=ClientEnt::UpdateActiveHandleF2C subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_UpdateActiveHandleF2C(u8* pThis)
{
    if (pThis[0xff0] && *(s32*)(pThis + 0xf2c) != -1)
        SubCall_1405F9AB0(pThis);
}

// @decomp va=0x140619bf0 symbol=ClientEnt_SetFlag31C status=cleaned name=ClientEnt::SetFlag31C subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEnt_SetFlag31C(u8* pThis, u32 nFlag, bool bSet)
{
    if (nFlag > 0x20000u)
        Warn_1408DDB70("Invalid flag with value %i passed in", nFlag);
    if (bSet)
        *(u32*)(pThis + 0x31c) |= nFlag;
    else
        *(u32*)(pThis + 0x31c) &= ~nFlag;
}
