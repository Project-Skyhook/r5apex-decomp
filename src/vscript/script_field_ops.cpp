// VScript and LSXRequest field accessors and decrement helper
#include "tier0/platform.h"

namespace
{
template<class T>
FORCEINLINE T& Field(void* self, int offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(self) + offset);
}

template<class T>
FORCEINLINE const T& Field(const void* self, int offset)
{
    return *reinterpret_cast<const T*>(static_cast<const byte*>(self) + offset);
}
}

// @decomp va=0x141083230 symbol=Script_Decrement_141083230 status=cleaned name=Script_Decrement subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Script_Decrement_141083230(void* self)
{
    --Field<u32>(self, 0x10);
}

// @decomp va=0x1410ac200 symbol=LSXRequest_Read_1410ac200 status=cleaned name=LSXRequest::vfunc_8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_1410ac200(const void* self)
{
    return Field<u32>(self, 0x200);
}

// @decomp va=0x1410ac210 symbol=LSXRequest_Read_1410ac210 status=cleaned name=LSXRequest::vfunc_8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_1410ac210(const void* self)
{
    return Field<u32>(self, 0x1f0);
}

// @decomp va=0x1410ac220 symbol=LSXRequest_Read_1410ac220 status=cleaned name=LSXRequest::vfunc_8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_1410ac220(const void* self)
{
    return Field<u32>(self, 0x160);
}

// @decomp va=0x1410ac230 symbol=LSXRequest_Read_1410ac230 status=cleaned name=LSXRequest::vfunc_8 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_1410ac230(const void* self)
{
    return Field<u32>(self, 0x120);
}

// @decomp va=0x1410ac800 symbol=LSXRequest_Constant_1410ac800 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac800(void*)
{
    return 0x9278053u;
}

// @decomp va=0x1410ac810 symbol=LSXRequest_Constant_1410ac810 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac810(void*)
{
    return 0xc0f62ddau;
}

// @decomp va=0x1410ac820 symbol=LSXRequest_Constant_1410ac820 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac820(void*)
{
    return 0x5428717au;
}

// @decomp va=0x1410ac830 symbol=LSXRequest_Constant_1410ac830 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac830(void*)
{
    return 0xa392ad5eu;
}

// @decomp va=0x1410ac840 symbol=LSXRequest_Constant_1410ac840 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac840(void*)
{
    return 0x8b7e8acbu;
}

// @decomp va=0x1410ac850 symbol=LSXRequest_Constant_1410ac850 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac850(void*)
{
    return 0x52134b5fu;
}

// @decomp va=0x1410ac860 symbol=LSXRequest_Constant_1410ac860 status=cleaned name=LSXRequest::vfunc_3 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u32 LSXRequest_Constant_1410ac860(void*)
{
    return 0x84e3f86du;
}
