#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140c47310 symbol=FieldOp_C47310 status=matched name=sub_140c47310 subsys=server_and_world
extern "C" DECOMP_NOINLINE int FieldOp_C47310(int** p)
{
    --**p;
    return 0;
}

// @decomp va=0x140d34250 symbol=shared_vfunc_d34250_D34250 status=matched name=shared_vfunc_d34250 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool shared_vfunc_d34250_D34250(u32* p, int index)
{
    return (p[0xf0/4] & (1u << index)) != 0;
}

// @decomp va=0x140d85590 symbol=CFunctor3_vfunc_0_D85590 status=matched name=CFunctor3::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE long CFunctor3_vfunc_0_D85590(long* p)
{
    return _InterlockedIncrement(p + 6);
}

// @decomp va=0x140dcc2f0 symbol=FieldOp_DCC2F0 status=matched name=sub_140dcc2f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* FieldOp_DCC2F0(void*, int* p, void* value)
{
    return p[0x7698/4] > 0 ? value : nullptr;
}

// @decomp va=0x140e1d480 symbol=CTEBeamFollow_vfunc_3_E1D480 status=matched name=CTEBeamFollow::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTEBeamFollow_vfunc_3_E1D480(int* p)
{
    if (p[22] != 1) p[22] = 1;
}

// @decomp va=0x140e5b720 symbol=FieldOp_E5B720 status=matched name=sub_140e5b720 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32* FieldOp_E5B720(u32* p)
{
    *reinterpret_cast<u64*>(p + 1) = 0;
    *p = 0;
    return p;
}

// @decomp va=0x140e13c00 symbol=CTeam_vfunc_286_E13C00 status=matched name=CTeam::vfunc_286 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 CTeam_vfunc_286_E13C00(u8* p, int index)
{
    return (*reinterpret_cast<u64**>(p + 0xb30))[index];
}
