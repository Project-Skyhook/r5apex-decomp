// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x140ec5770 symbol=shared_vfunc_ec5770_140EC5770 status=cleaned name=shared_vfunc_ec5770 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float shared_vfunc_ec5770_140EC5770(const u8* self)
{
    float v2 = *reinterpret_cast<const float*>(self + 0xB14);
    float v1 = *reinterpret_cast<const float*>(self + 0x65C8);
    if (v1 > 0.0f && v1 > v2)
        return v1;
    return v2;
}
