#include "tier0/platform.h"

extern "C" bool QueryPair_140F924A0(void*, void*, int, int, int);

// @decomp va=0x140c61d20 symbol=Script_IsCriticalHit_140C61D20 status=cleaned name=Script_IsCriticalHit subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Script_IsCriticalHit_140C61D20(
    void* first, void* second, int hitGroup, int damageType, int flags)
{
    return QueryPair_140F924A0(first, second, hitGroup, damageType, flags);
}
