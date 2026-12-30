#include <intrin.h>
#include "tier0/platform.h"

extern "C" bool CAI_Settings_CheckAliveAndType9Or10(u8*);

// @decomp va=0x140b5df30 symbol=CanSelectTarget_140B5DF30 status=cleaned name=CanSelectTarget subsys=animation
extern "C" DECOMP_NOINLINE bool CanSelectTarget_140B5DF30(u8* self, u8* target)
{
    using Query = bool (*)(u8*);
    if (!target || (target[0x350] & 0x10))
        return false;
    if ((*reinterpret_cast<Query**>(self))[0x2f0 / 8](self) && (*reinterpret_cast<Query**>(target))[0x300 / 8](target))
        return false;
    if (CAI_Settings_CheckAliveAndType9Or10(target))
        return false;
    u8 type = target[0x354];
    if (type == 1 || type == 2 || type == 6)
        goto accept;
    _ReadBarrier();
    if (type == 11)
        goto accept;
    _ReadBarrier();
    return false;
accept:
    return true;
}
