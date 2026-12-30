// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
#include "tier0/platform.h"

// @decomp va=0x140bf05a0 symbol=SubObj_CompareDoubleDist_140BF05A0 status=cleaned name=sub_140bf05a0 subsys=particles
extern "C" DECOMP_NOINLINE bool SubObj_CompareDoubleDist_140BF05A0(u8* self, u8* other)
{
    if (other)
    {
        typedef float (*GetValFn)(u8*);
        u8* sub = *reinterpret_cast<u8**>(self + 0x3b8);
        float a = reinterpret_cast<GetValFn>((*reinterpret_cast<void***>(other))[0xd0 / 8])(other);
        float b = reinterpret_cast<GetValFn>((*reinterpret_cast<void***>(sub))[0xd0 / 8])(sub);
        if (a > b * 2.0f)
            return true;
    }
    return false;
}
