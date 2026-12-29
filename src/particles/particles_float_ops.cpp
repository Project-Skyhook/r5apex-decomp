// CCollisionProperty float field accessor
#include "tier0/platform.h"

// @decomp va=0x140b37f30 symbol=GetFloatField_140B37F30 status=cleaned name=CCollisionProperty::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE float GetFloatField_140B37F30(const u8* self)
{
    return *reinterpret_cast<const float*>(self + 0x70);
}
