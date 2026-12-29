// Server: evaluates a cone filter predicate against an entity.
#include "tier0/platform.h"
extern "C" u8* g_Ignore_14D4ECEF8;
extern "C" bool Check_140BCB8C0(void*);
extern "C" void Append_1406986F0(void*, void*);

// @decomp va=0x140c4a830 symbol=ConeFilter_140C4A830 status=cleaned name=ConeFilter subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ConeFilter_140C4A830(u8* self, u8* pItem)
{
    u8* pEnt = *(u8**)(pItem + 0x60);
    if (!pEnt || pEnt == g_Ignore_14D4ECEF8 || *(int*)(pEnt + 0x5ac) != 0)
        return false;
    if (!Check_140BCB8C0(pItem))
        return false;
    Append_1406986F0(self + 0xd0, pItem + 0x60);
    return true;
}
