#include "decomp_types.h"

// @decomp va=0x1407f16f0 symbol=Collision_CheckKind_1407F16F0 status=cleaned name=sub_1407f16f0 subsys=animation
extern "C" DECOMP_NOINLINE bool Collision_CheckKind_1407F16F0(u8* pSelf)
{
    u8 nKind = pSelf[0x2c];
    if (nKind == 0 || nKind == 2 || nKind == 10 || nKind == 11)
    {
        u8* pEnt = *reinterpret_cast<u8**>(pSelf + 8);
        if (!reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt))[0x4b8 / 8])(pEnt))
        {
            u8* pEnt2 = *reinterpret_cast<u8**>(pSelf + 8);
            reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt2))[0x598 / 8])(pEnt2);
        }
        if (pSelf[0x2c] == 11)
        {
            u8* pEnt3 = *reinterpret_cast<u8**>(pSelf + 8);
            if (reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(pEnt3))[0x590 / 8])(pEnt3))
                return true;
        }
        return false;
    }
    return true;
}
