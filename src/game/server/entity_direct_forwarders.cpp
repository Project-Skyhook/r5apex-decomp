#include "tier0/platform.h"

extern "C" void Sub_140E37010(void* data); // 0x140e37010

// @decomp va=0x140c94d20 symbol=Method_Forward_140C94D20 status=matched name=shared_vfunc_c94d20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_Forward_140C94D20(byte* self)
{
    if (!self)
        return;
    Sub_140E37010(self + 0x40);
}
