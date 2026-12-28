#include "tier0/platform.h"

extern "C" void Sub_140CFA3C0(void* self, void* entity); // 0x140cfa3c0

// @decomp va=0x140e817f0 symbol=CNodeEnt_Forward_140E817F0 status=cleaned name=CNodeEnt::vfunc_19 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CNodeEnt_Forward_140E817F0(void* self)
{
    Sub_140CFA3C0(self, nullptr);
}
