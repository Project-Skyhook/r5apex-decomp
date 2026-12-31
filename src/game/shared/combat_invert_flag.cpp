#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140aa8ac0 symbol=Combat_InvertFlag status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Combat_InvertFlag(void*, u8 value)
{
    u8 flag;
    _addcarry_u8(0, value ^ 1, 0, &flag);
    return flag;
}
