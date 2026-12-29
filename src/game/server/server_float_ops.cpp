// Server float-to-integer conversion and networked float update helpers.
#include "tier0/platform.h"

extern "C" void SetServerFloat_140BFB7A0(void*, int, float);

extern "C" void ServerUpdate_140DDA000(u8*);

// @decomp va=0x140d2a850 symbol=GetFloatConstant_140D2A850 status=cleaned name=shared_vfunc_d2a850 subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetFloatConstant_140D2A850()
{
    return 350.0f;
}

// @decomp va=0x140d2a8c0 symbol=GetFloatConstant_140D2A8C0 status=cleaned name=shared_vfunc_d2a8c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetFloatConstant_140D2A8C0()
{
    return 1024.0f;
}

// @decomp va=0x140d34160 symbol=SetIntegerFromFloat_140D34160 status=cleaned name=SetIntegerFromFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIntegerFromFloat_140D34160(u8* self, float value)
{
    *reinterpret_cast<int*>(self + 0x40) = static_cast<int>(value);
}

// @decomp va=0x140d34180 symbol=GetIntegerAsFloat_140D34180 status=cleaned name=GetIntegerAsFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetIntegerAsFloat_140D34180(const u8* self)
{
    return static_cast<float>(*reinterpret_cast<const int*>(self + 0x40));
}

// @decomp va=0x140d54150 symbol=GetFloatConstant_140D54150 status=cleaned name=shared_vfunc_d54150 subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetFloatConstant_140D54150()
{
    return 1.8f;
}

// @decomp va=0x140dd8470 symbol=SetServerFloatSlot_140DD8470 status=cleaned name=sub_140dd8470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetServerFloatSlot_140DD8470(void* self, float value)
{
    SetServerFloat_140BFB7A0(self, 8, value);
}

// @decomp va=0x140dd9ff0 symbol=UpdateServerFloat_140DD9FF0 status=cleaned name=UpdateServerFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateServerFloat_140DD9FF0(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x7228) = value;
    ServerUpdate_140DDA000(self);
}
