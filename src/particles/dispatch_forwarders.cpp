#include "tier0/platform.h"

// Direct forwarding stubs preserve the incoming argument registers.

extern "C" u64 DispatchTarget_140BCF0E0(void*, u64, u64, u64);

// @decomp va=0x140bcf0d0 symbol=Dispatch_140BCF0D0 status=cleaned name=Particles::DispatchForward4_A subsys=particles
extern "C" DECOMP_NOINLINE u64 Dispatch_140BCF0D0(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_140BCF0E0(self, arg2, arg3, arg4);
}

extern "C" u64 DispatchTarget_140F60320(void*, u64, u64, u64);

// @decomp va=0x140f62050 symbol=Dispatch_140F62050 status=cleaned name=Particles::DispatchForward4_B subsys=particles
extern "C" DECOMP_NOINLINE u64 Dispatch_140F62050(void* self, u64 arg2, u64 arg3, u64 arg4)
{
    return DispatchTarget_140F60320(self, arg2, arg3, arg4);
}

extern "C" u64 ForwardTo_140B70CD0(u64, u64);

// @decomp va=0x140b71110 symbol=ForwardArgs_B71110 status=cleaned name=Particles::ForwardMember0x08 subsys=particles
extern "C" DECOMP_NOINLINE u64 ForwardArgs_B71110(u64 a, u64, u64, u64)
{
    return ForwardTo_140B70CD0(a, *reinterpret_cast<u64*>(a + 8));
}
