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

extern byte g_Field_14172AF40[];
extern byte g_Field_14172AF80[];
extern byte g_Field_14172B000[];
extern byte g_Field_14172B250[];
extern byte g_Field_14172B310[];
extern byte g_Field_14172B390[];
extern byte g_Field_14172B410[];
extern byte g_Field_14172B490[];
extern byte g_Field_14172B510[];
extern byte g_Field_14172B5D0[];
extern byte g_Field_14172B710[];
extern byte g_Field_14172B750[];
extern byte g_Field_14172B790[];
extern byte g_Field_14172B7D0[];
extern byte g_Field_14172B860[];
extern byte g_Field_14172B8A0[];
extern byte g_Field_14172BA60[];
extern byte g_Field_14172BAA0[];
extern byte g_Field_14172BC20[];
extern byte g_Field_14172BDA0[];
extern byte g_Field_14172BDE0[];
extern byte g_Field_14172BE20[];
extern byte g_Field_14172BE60[];
extern byte g_Field_14172BEA0[];
extern byte g_Field_14172BEE0[];
extern byte g_Field_1427C3F70[];
extern byte g_Field_1427C3FF0[];
extern byte g_Field_165DB1750[];

// @decomp va=0x140e81380 symbol=Ai_Check_140e81380 status=matched name=sub_140e81380 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_Check_140e81380(const void* self)
{
    return Field<u32>(self, 0x5b40) != 0;
}

// @decomp va=0x140e815c0 symbol=Ai_Read_140e815c0 status=matched name=sub_140e815c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8 Ai_Read_140e815c0(const void* self)
{
    return Field<u8>(self, 0x63fd);
}

// @decomp va=0x140e815d0 symbol=Ai_Read_140e815d0 status=matched name=sub_140e815d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8 Ai_Read_140e815d0(const void* self)
{
    return Field<u8>(self, 0xff8);
}

// @decomp va=0x140e81600 symbol=Ai_Set_140e81600 status=matched name=sub_140e81600 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140e81600(void* self, u8 value)
{
    Field<u8>(self, 0x5c00) = value;
}

// @decomp va=0x140e81610 symbol=Ai_Read_140e81610 status=matched name=sub_140e81610 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8 Ai_Read_140e81610(const void* self)
{
    return Field<u8>(self, 0x5c00);
}

// @decomp va=0x140e81920 symbol=CAI_BaseActor_Address_140e81920 status=matched name=CAI_BaseActor::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_BaseActor_Address_140e81920(void*)
{
    return g_Field_14172BEE0;
}

// @decomp va=0x140e85d20 symbol=CAI_AssaultBehavior_GetName_140e85d20 status=cleaned name=CAI_AssaultBehavior::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_AssaultBehavior_GetName_140e85d20(void*)
{
    return "Assault";
}

// @decomp va=0x140e85d30 symbol=CAI_FollowBehavior_GetName_140e85d30 status=cleaned name=CAI_FollowBehavior::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_FollowBehavior_GetName_140e85d30(void*)
{
    return "Follow";
}

// @decomp va=0x140e87570 symbol=Ai_Read_140e87570 status=matched name=shared_vfunc_e87570 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 Ai_Read_140e87570(const void* self)
{
    return Field<u32>(self, 0x65c4);
}

// @decomp va=0x140e8e2d0 symbol=Ai_ReadBits_140e8e2d0 status=matched name=sub_140e8e2d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8 Ai_ReadBits_140e8e2d0(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x64a8) >> 1) & 1);
}

// @decomp va=0x140e980e0 symbol=Ai_Read_140e980e0 status=matched name=sub_140e980e0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 Ai_Read_140e980e0(const void* self)
{
    return Field<u32>(self, 0x5b44);
}

// @decomp va=0x140e9a5d0 symbol=Ai_Check_140e9a5d0 status=matched name=shared_vfunc_e9a5d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_Check_140e9a5d0(const void* self)
{
    return Field<s32>(self, 0x5aa4) <= 1;
}

// @decomp va=0x140e9a810 symbol=Ai_Set_140e9a810 status=matched name=sub_140e9a810 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140e9a810(void* self)
{
    Field<u32>(self, 0x5eb4) = 0xbf800000;
}

// @decomp va=0x140e9a880 symbol=Ai_Set_140e9a880 status=matched name=sub_140e9a880 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140e9a880(void* self)
{
    Field<u32>(self, 0x5eb8) = 0xbf800000;
}

// @decomp va=0x140ea3d20 symbol=Ai_Check_140ea3d20 status=matched name=sub_140ea3d20 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_Check_140ea3d20(const void* self)
{
    return Field<u32>(self, 0xd04) == 0x33;
}

// @decomp va=0x140ea5930 symbol=CEntityFactory_Address_140ea5930 status=matched name=CEntityFactory::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140ea5930(void*)
{
    return g_Field_14172AF80;
}

// @decomp va=0x140eaf3a0 symbol=Ai_Address_140eaf3a0 status=matched name=shared_vfunc_eaf3a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Ai_Address_140eaf3a0(void*)
{
    return g_Field_1427C3F70;
}

// @decomp va=0x140eb5a00 symbol=Ai_Address_140eb5a00 status=matched name=shared_vfunc_eb5a00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Ai_Address_140eb5a00(void*)
{
    return g_Field_165DB1750;
}

// @decomp va=0x140ec0100 symbol=Ai_Set_140ec0100 status=matched name=sub_140ec0100 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140ec0100(void* self)
{
    Field<u32>(self, 0x5b24) = 0xffffffff;
}

// @decomp va=0x140ec0180 symbol=Ai_Set_140ec0180 status=matched name=sub_140ec0180 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140ec0180(void* self)
{
    Field<u32>(self, 0x5b28) = 0xffffffff;
}

// @decomp va=0x140ec01f0 symbol=Ai_Set_140ec01f0 status=matched name=sub_140ec01f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140ec01f0(void* self, u32 value)
{
    Field<u32>(self, 0x5bfc) |= value;
}

// @decomp va=0x140ec0270 symbol=Ai_HasFlags_140ec0270 status=matched name=sub_140ec0270 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_HasFlags_140ec0270(const void* self, u32 mask)
{
    return (Field<u32>(self, 0x5bfc) & mask) != 0;
}

// @decomp va=0x140ec02c0 symbol=Ai_HasFlags_140ec02c0 status=matched name=sub_140ec02c0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_HasFlags_140ec02c0(const void* self, u32 mask)
{
    return (Field<u32>(self, 0x5bf8) & mask) != 0;
}

// @decomp va=0x140ec02d0 symbol=Ai_Set_140ec02d0 status=matched name=sub_140ec02d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140ec02d0(void* self, u8 value)
{
    Field<u8>(self, 0x5e02) = value;
}

// @decomp va=0x140ec1b00 symbol=CAI_SearchBehavior_GetName_140ec1b00 status=cleaned name=CAI_SearchBehavior::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_SearchBehavior_GetName_140ec1b00(void*)
{
    return "Search";
}

// @decomp va=0x140ec1b10 symbol=CAI_PatrolBehavior_GetName_140ec1b10 status=cleaned name=CAI_PatrolBehavior::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* CAI_PatrolBehavior_GetName_140ec1b10(void*)
{
    return "Patrol";
}

// @decomp va=0x140ec1e70 symbol=CAI_BaseFlyingBot_Address_140ec1e70 status=matched name=CAI_BaseFlyingBot::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_BaseFlyingBot_Address_140ec1e70(void*)
{
    return g_Field_14172BDE0;
}

// @decomp va=0x140ecaa80 symbol=Ai_Check_140ecaa80 status=matched name=sub_140ecaa80 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool Ai_Check_140ecaa80(const void* self)
{
    return Field<u32>(self, 0xd04) == 0x49;
}

// @decomp va=0x140edd520 symbol=Ai_Set_140edd520 status=matched name=sub_140edd520 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140edd520(void* self)
{
    Field<u8>(self, 0x5dfc) = 1;
}

// @decomp va=0x140eddaf0 symbol=CAI_Component_Address_140eddaf0 status=matched name=CAI_Component::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Component_Address_140eddaf0(void*)
{
    return g_Field_14172AF40;
}

// @decomp va=0x140edec50 symbol=Ai_Set_140edec50 status=matched name=shared_vfunc_edec50 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Ai_Set_140edec50(void* self)
{
    Field<u8>(self, 0x38) = 0;
}

// @decomp va=0x140edf220 symbol=CEntityFactory_Address_140edf220 status=matched name=CEntityFactory::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140edf220(void*)
{
    return g_Field_14172B250;
}

// @decomp va=0x140edf540 symbol=CAI_AssaultBehavior_Address_140edf540 status=matched name=CAI_AssaultBehavior::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_AssaultBehavior_Address_140edf540(void*)
{
    return g_Field_14172BE60;
}

// @decomp va=0x140ee1780 symbol=CAI_FollowBehavior_Address_140ee1780 status=matched name=CAI_FollowBehavior::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_FollowBehavior_Address_140ee1780(void*)
{
    return g_Field_14172BE20;
}

// @decomp va=0x140eeb870 symbol=CAI_SearchBehavior_Address_140eeb870 status=matched name=CAI_SearchBehavior::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_SearchBehavior_Address_140eeb870(void*)
{
    return g_Field_14172BDA0;
}

// @decomp va=0x140eebad0 symbol=CAI_PatrolBehavior_Address_140eebad0 status=matched name=CAI_PatrolBehavior::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_PatrolBehavior_Address_140eebad0(void*)
{
    return g_Field_14172BEA0;
}

// @decomp va=0x140eebc20 symbol=CAI_BlendedMotor_Address_140eebc20 status=matched name=CAI_BlendedMotor::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_BlendedMotor_Address_140eebc20(void*)
{
    return g_Field_14172B510;
}

// @decomp va=0x140ef9c70 symbol=CEntityFactory_Address_140ef9c70 status=matched name=CEntityFactory::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140ef9c70(void*)
{
    return g_Field_14172BA60;
}

// @decomp va=0x140efa5f0 symbol=CEntityFactory_Address_140efa5f0 status=matched name=CEntityFactory::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140efa5f0(void*)
{
    return g_Field_14172B410;
}

// @decomp va=0x140efaeb0 symbol=CAI_RadialLinkController_Address_140efaeb0 status=matched name=CAI_RadialLinkController::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_RadialLinkController_Address_140efaeb0(void*)
{
    return g_Field_14172B8A0;
}

// @decomp va=0x140efc940 symbol=CAI_Hint_Address_140efc940 status=matched name=CAI_Hint::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Hint_Address_140efc940(void*)
{
    return g_Field_14172B790;
}

// @decomp va=0x140efc950 symbol=CAI_Hint_Address_140efc950 status=matched name=CAI_Hint::vfunc_6 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Hint_Address_140efc950(void*)
{
    return g_Field_1427C3FF0;
}

// @decomp va=0x140eff0d0 symbol=CNodeEnt_Address_140eff0d0 status=matched name=CNodeEnt::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CNodeEnt_Address_140eff0d0(void*)
{
    return g_Field_14172B5D0;
}

// @decomp va=0x140eff5c0 symbol=CTraverseRef_Address_140eff5c0 status=matched name=CTraverseRef::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CTraverseRef_Address_140eff5c0(void*)
{
    return g_Field_14172B7D0;
}

// @decomp va=0x140eff5f0 symbol=CAI_TestHull_Address_140eff5f0 status=matched name=CAI_TestHull::vfunc_5 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_TestHull_Address_140eff5f0(void*)
{
    return g_Field_14172B750;
}

// @decomp va=0x140eff9f0 symbol=CAI_LocalNavigator_Address_140eff9f0 status=matched name=CAI_LocalNavigator::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_LocalNavigator_Address_140eff9f0(void*)
{
    return g_Field_14172B000;
}

// @decomp va=0x140f02160 symbol=CAI_Enemies_Address_140f02160 status=matched name=CAI_Enemies::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Enemies_Address_140f02160(void*)
{
    return g_Field_14172B310;
}

// @decomp va=0x140f03420 symbol=CAI_Motor_Address_140f03420 status=matched name=CAI_Motor::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Motor_Address_140f03420(void*)
{
    return g_Field_14172B860;
}

// @decomp va=0x140f041c0 symbol=CAI_Motor_Set_140f041c0 status=matched name=CAI_Motor::vfunc_11 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_Motor_Set_140f041c0(void* self)
{
    Field<u8>(self, 0xbc) = 1;
}

// @decomp va=0x140f05970 symbol=CAI_MoveProbe_Address_140f05970 status=matched name=CAI_MoveProbe::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_MoveProbe_Address_140f05970(void*)
{
    return g_Field_14172B710;
}

// @decomp va=0x140f0b4c0 symbol=CAI_MoveAndShootOverlay_Address_140f0b4c0 status=matched name=CAI_MoveAndShootOverlay::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_MoveAndShootOverlay_Address_140f0b4c0(void*)
{
    return g_Field_14172B390;
}

// @decomp va=0x140f0d510 symbol=CAI_Navigator_Address_140f0d510 status=matched name=CAI_Navigator::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Navigator_Address_140f0d510(void*)
{
    return g_Field_14172B490;
}

// @decomp va=0x140f1d5e0 symbol=CEntityFactory_Address_140f1d5e0 status=matched name=CEntityFactory::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140f1d5e0(void*)
{
    return g_Field_14172BC20;
}

// @decomp va=0x140f2b8c0 symbol=CAI_Pathfinder_Address_140f2b8c0 status=matched name=CAI_Pathfinder::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* CAI_Pathfinder_Address_140f2b8c0(void*)
{
    return g_Field_14172BAA0;
}

// @decomp va=0x140f34fc0 symbol=CEntityFactory_Constant_140f34fc0 status=cleaned name=CEntityFactory::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140f34fc0(void*)
{
    return 0xb80u;
}

// @decomp va=0x140f34ff0 symbol=CEntityFactory_Constant_140f34ff0 status=cleaned name=CEntityFactory::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140f34ff0(void*)
{
    return 0x6660u;
}

// @decomp va=0x140f35700 symbol=CEntityFactory_Constant_140f35700 status=cleaned name=CEntityFactory::vfunc_2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140f35700(void*)
{
    return 0x6650u;
}
