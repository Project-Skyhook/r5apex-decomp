// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct CEntCachedVec
{
    u8 pad00[0xdc];
    Vector m_vecCached;
};

extern "C" Vector g_Invalid_141F06DE0;
extern "C" Vector* ComputeCachedVec_140CA4490(CEntCachedVec*, Vector*);
}

// @decomp va=0x140ca4600 symbol=Entity_GetCachedVec_140CA4600 status=cleaned name=GetCachedVector subsys=server_and_world
extern "C" Vector* Entity_GetCachedVec_140CA4600(CEntCachedVec* self)
{
    Vector* cached = &self->m_vecCached;
    if (g_Invalid_141F06DE0.x == cached->x &&
        g_Invalid_141F06DE0.y == cached->y &&
        g_Invalid_141F06DE0.z == cached->z)
    {
        Vector tmp;
        Vector* res = ComputeCachedVec_140CA4490(self, &tmp);
        cached->x = res->x;
        cached->y = res->y;
        cached->z = res->z;
    }
    return PointerOps::ThroughCarry(cached);
}
