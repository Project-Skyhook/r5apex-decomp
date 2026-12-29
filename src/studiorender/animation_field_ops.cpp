// Entity animation and state field readers, writers, and address helpers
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

extern byte g_Field_141722770[];
extern byte g_Field_1417227F0[];
extern byte g_Field_141722870[];
extern byte g_Field_141722940[];
extern byte g_Field_1417229C0[];
extern byte g_Field_14183F938[];
extern byte g_Field_14183FCF8[];
extern byte g_Field_14183FF78[];
extern byte g_Field_1418410F8[];
extern byte g_Field_1418414B8[];
extern byte g_Field_141842278[];
extern byte g_Field_141843D78[];
extern byte g_Field_1422E5050[];
extern byte g_Field_1423035B0[];

// @decomp va=0x1407c1790 symbol=Animation_Read_1407c1790 status=cleaned name=Animation_GetU8_0xa2e subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_Read_1407c1790(const void* self)
{
    return Field<u8>(self, 0xa2e);
}

// @decomp va=0x1407c31b0 symbol=Animation_Set_1407c31b0 status=cleaned name=Animation_SetU8_0xb1c subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407c31b0(void* self, u8 value)
{
    Field<u8>(self, 0xb1c) = value;
}

// @decomp va=0x1407c3300 symbol=Animation_Set_1407c3300 status=cleaned name=Animation_SetU8_0xa32 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407c3300(void* self, u8 value)
{
    Field<u8>(self, 0xa32) = value;
}

// @decomp va=0x1407ce560 symbol=Animation_Set_1407ce560 status=cleaned name=Animation_SetU8_0x2505 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407ce560(void* self)
{
    Field<u8>(self, 0x2505) = 1;
}

// @decomp va=0x1407ce570 symbol=Animation_Set_1407ce570 status=cleaned name=Animation_SetU8_0x2505_2 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407ce570(void* self)
{
    Field<u8>(self, 0x2505) = 0;
}

// @decomp va=0x1407cf240 symbol=Animation_Address_1407cf240 status=cleaned name=Animation_Addr_0x16b0 subsys=animation
extern "C" DECOMP_NOINLINE void* Animation_Address_1407cf240(void* self)
{
    return static_cast<byte*>(self) + 0x16b0;
}

// @decomp va=0x1407d47b0 symbol=Animation_Read_1407d47b0 status=cleaned name=Animation_GetU32_0x1690 subsys=animation
extern "C" DECOMP_NOINLINE u32 Animation_Read_1407d47b0(const void* self)
{
    return Field<u32>(self, 0x1690);
}

// @decomp va=0x1407d47e0 symbol=Animation_Read_1407d47e0 status=cleaned name=Animation_GetU32_0x1694 subsys=animation
extern "C" DECOMP_NOINLINE u32 Animation_Read_1407d47e0(const void* self)
{
    return Field<u32>(self, 0x1694);
}

// @decomp va=0x1407d6f00 symbol=Animation_Read_1407d6f00 status=cleaned name=Animation_Gets8_0x730 subsys=animation
extern "C" DECOMP_NOINLINE s32 Animation_Read_1407d6f00(const void* self)
{
    return Field<s8>(self, 0x730);
}

// @decomp va=0x1407d9440 symbol=Animation_Read_1407d9440 status=cleaned name=Animation_GetU64_0x88 subsys=animation
extern "C" DECOMP_NOINLINE u64 Animation_Read_1407d9440(const void* self)
{
    return Field<u64>(self, 0x88);
}

// @decomp va=0x1407d9d20 symbol=Animation_Read_1407d9d20 status=cleaned name=Animation_GetU8_0x440 subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_Read_1407d9d20(const void* self)
{
    return Field<u8>(self, 0x440);
}

// @decomp va=0x1407d9f10 symbol=Animation_Set_1407d9f10 status=cleaned name=Animation_SetU8_0x505 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407d9f10(void* self, u8 value)
{
    Field<u8>(self, 0x505) = value;
}

// @decomp va=0x1407da660 symbol=Animation_Read_1407da660 status=cleaned name=Animation_GetU8_0x452 subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_Read_1407da660(const void* self)
{
    return Field<u8>(self, 0x452);
}

// @decomp va=0x1407db550 symbol=Animation_Address_1407db550 status=cleaned name=Animation_Addr_0x630 subsys=animation
extern "C" DECOMP_NOINLINE void* Animation_Address_1407db550(void* self)
{
    return static_cast<byte*>(self) + 0x630;
}

// @decomp va=0x1407db670 symbol=Animation_Address_1407db670 status=cleaned name=Animation_Addr_0x670 subsys=animation
extern "C" DECOMP_NOINLINE void* Animation_Address_1407db670(void* self)
{
    return static_cast<byte*>(self) + 0x670;
}

// @decomp va=0x1407dbc20 symbol=Animation_Read_1407dbc20 status=cleaned name=Animation_GetU32_0x404 subsys=animation
extern "C" DECOMP_NOINLINE u32 Animation_Read_1407dbc20(const void* self)
{
    return Field<u32>(self, 0x404);
}

// @decomp va=0x1407dbc70 symbol=Animation_Set_1407dbc70 status=cleaned name=Animation_SetU32_0x408 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407dbc70(void* self, u32 value)
{
    Field<u32>(self, 0x408) = value;
}

// @decomp va=0x1407dbc90 symbol=Animation_Set_1407dbc90 status=cleaned name=Animation_SetMask_0x3e8 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407dbc90(void* self)
{
    Field<u32>(self, 0x3e8) |= 0x20;
}

// @decomp va=0x1407dbca0 symbol=Animation_Set_1407dbca0 status=cleaned name=Animation_ClearMask_0x3e8 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407dbca0(void* self)
{
    Field<u32>(self, 0x3e8) &= 0xffffffdf;
}

// @decomp va=0x1407dbcb0 symbol=Animation_Set_1407dbcb0 status=cleaned name=Animation_SetU32_0x3e8 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407dbcb0(void* self, u32 value)
{
    Field<u32>(self, 0x3e8) = value;
}

// @decomp va=0x1407dd0a0 symbol=Animation_ReadBits_1407dd0a0 status=cleaned name=Animation_GetBits_0x397_m1 subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_ReadBits_1407dd0a0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x397) & 1);
}

// @decomp va=0x1407dd0e0 symbol=C_BaseGrenade_Address_1407dd0e0 status=cleaned name=C_BaseGrenade::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_Address_1407dd0e0(void*)
{
    return g_Field_14183FCF8;
}

// @decomp va=0x1407dd990 symbol=C_BaseGrenade_Address_1407dd990 status=cleaned name=C_BaseGrenade::vfunc_14 subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_Address_1407dd990(void*)
{
    return g_Field_1417227F0;
}

// @decomp va=0x1407ddef0 symbol=C_BaseGrenade_Address_1407ddef0 status=cleaned name=C_BaseGrenade::vfunc_16 subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_Address_1407ddef0(void*)
{
    return g_Field_1422E5050;
}

// @decomp va=0x1407df5e0 symbol=Animation_Read_1407df5e0 status=cleaned name=Animation_GetU8_0x2810 subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_Read_1407df5e0(const void* self)
{
    return Field<u8>(self, 0x2810);
}

// @decomp va=0x1407e1910 symbol=Animation_Set_1407e1910 status=cleaned name=Animation_SetU8_0x2801 subsys=animation
extern "C" DECOMP_NOINLINE void Animation_Set_1407e1910(void* self, u8 value)
{
    Field<u8>(self, 0x2801) = value;
}

// @decomp va=0x1407e21f0 symbol=C_BaseGrenade_Constant_1407e21f0 status=cleaned name=C_BaseGrenade::vfunc_145 subsys=animation
extern "C" DECOMP_NOINLINE u32 C_BaseGrenade_Constant_1407e21f0(void*)
{
    return 0x4640400bu;
}

// @decomp va=0x1407e37c0 symbol=C_BaseViewModel_Address_1407e37c0 status=cleaned name=C_BaseViewModel::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_Address_1407e37c0(void*)
{
    return g_Field_1418414B8;
}

// @decomp va=0x1407e68c0 symbol=C_BaseViewModel_Address_1407e68c0 status=cleaned name=C_BaseViewModel::vfunc_14 subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_Address_1407e68c0(void*)
{
    return g_Field_141722870;
}

// @decomp va=0x1407e8c90 symbol=C_InfoTargetMinimap_Address_1407e8c90 status=cleaned name=C_InfoTargetMinimap::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_InfoTargetMinimap_Address_1407e8c90(void*)
{
    return g_Field_141842278;
}

// @decomp va=0x1407e8e00 symbol=C_Beam_Address_1407e8e00 status=cleaned name=C_Beam::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_Beam_Address_1407e8e00(void*)
{
    return g_Field_14183FF78;
}

// @decomp va=0x1407ea390 symbol=C_Beam_Address_1407ea390 status=cleaned name=C_Beam::vfunc_14 subsys=animation
extern "C" DECOMP_NOINLINE void* C_Beam_Address_1407ea390(void*)
{
    return g_Field_141722940;
}

// @decomp va=0x1407ec060 symbol=C_InfoTarget_Address_1407ec060 status=cleaned name=C_InfoTarget::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_InfoTarget_Address_1407ec060(void*)
{
    return g_Field_141843D78;
}

// @decomp va=0x1407ec8e0 symbol=C_InfoTargetGravity_Address_1407ec8e0 status=cleaned name=C_InfoTargetGravity::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_InfoTargetGravity_Address_1407ec8e0(void*)
{
    return g_Field_14183F938;
}

// @decomp va=0x1407eedd0 symbol=C_CollisionProperty_Address_1407eedd0 status=cleaned name=C_CollisionProperty::vfunc_34 subsys=animation
extern "C" DECOMP_NOINLINE void* C_CollisionProperty_Address_1407eedd0(void*)
{
    return g_Field_1417229C0;
}

// @decomp va=0x1407ef850 symbol=C_CollisionProperty_Read_1407ef850 status=cleaned name=C_CollisionProperty::vfunc_23 subsys=animation
extern "C" DECOMP_NOINLINE u8 C_CollisionProperty_Read_1407ef850(const void* self)
{
    return Field<u8>(self, 0x2e);
}

// @decomp va=0x1407ef8f0 symbol=C_CollisionProperty_Read_1407ef8f0 status=cleaned name=C_CollisionProperty::vfunc_18 subsys=animation
extern "C" DECOMP_NOINLINE u8 C_CollisionProperty_Read_1407ef8f0(const void* self)
{
    return Field<u8>(self, 0x2c);
}

// @decomp va=0x1407eff60 symbol=C_CollisionProperty_Address_1407eff60 status=cleaned name=C_CollisionProperty::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE void* C_CollisionProperty_Address_1407eff60(void* self)
{
    return static_cast<byte*>(self) + 0x10;
}

// @decomp va=0x1407eff70 symbol=C_CollisionProperty_Address_1407eff70 status=cleaned name=C_CollisionProperty::vfunc_2 subsys=animation
extern "C" DECOMP_NOINLINE void* C_CollisionProperty_Address_1407eff70(void* self)
{
    return static_cast<byte*>(self) + 0x1c;
}

// @decomp va=0x1407f2d70 symbol=C_PropDoor_Address_1407f2d70 status=cleaned name=C_PropDoor::vfunc_14 subsys=animation
extern "C" DECOMP_NOINLINE void* C_PropDoor_Address_1407f2d70(void*)
{
    return g_Field_141722770;
}

// @decomp va=0x1407f3660 symbol=C_PropDoor_Address_1407f3660 status=cleaned name=C_PropDoor::vfunc_3 subsys=animation
extern "C" DECOMP_NOINLINE void* C_PropDoor_Address_1407f3660(void*)
{
    return g_Field_1418410F8;
}

// @decomp va=0x1407f88d0 symbol=Animation_Read_1407f88d0 status=cleaned name=Animation_GetU8_0x1384 subsys=animation
extern "C" DECOMP_NOINLINE u8 Animation_Read_1407f88d0(const void* self)
{
    return Field<u8>(self, 0x1384);
}

// @decomp va=0x1407f88e0 symbol=C_PropDoor_Address_1407f88e0 status=cleaned name=C_PropDoor::vfunc_16 subsys=animation
extern "C" DECOMP_NOINLINE void* C_PropDoor_Address_1407f88e0(void*)
{
    return g_Field_1423035B0;
}
