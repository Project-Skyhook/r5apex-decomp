#include <intrin.h>
#include "tier0/platform.h"

extern "C" bool IsBlocked_1407BE620(u8*);

// @decomp va=0x1407d7db0 symbol=CanSelectTarget_1407D7DB0 status=cleaned name=CanSelectTarget subsys=animation
extern "C" DECOMP_NOINLINE bool CanSelectTarget_1407D7DB0(u8* self, u8* target)
{
    using QueryFlags = int (*)(u8*);
    using Query = bool (*)(u8*);
    if (!target || ((*reinterpret_cast<QueryFlags**>(target))[0x290 / 8](target) & 0x10))
        return false;
    if ((*reinterpret_cast<Query**>(self))[0x4c0 / 8](self) && (*reinterpret_cast<Query**>(target))[0x4d8 / 8](target))
        return false;
    if (IsBlocked_1407BE620(target))
        return false;
    u8 type = target[0x484];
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
