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

extern u32 g_Field_14171FB20;
extern u8 g_Field_14171C19B;
extern u8 g_Field_14D4108BE;

// @decomp va=0x140544770 symbol=CMatSystemSurface_Set_140544770 status=matched name=CMatSystemSurface::vfunc_22 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Set_140544770(void* self, u32 value)
{
    Field<u32>(self, 0x110) = value;
}

// @decomp va=0x140544780 symbol=LSXRequest_Read_140544780 status=matched name=LSXRequest::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_140544780(const void* self)
{
    return Field<u32>(self, 0x110);
}

// @decomp va=0x140544a60 symbol=CMatSystemSurface_Increment_140544a60 status=matched name=CMatSystemSurface::vfunc_49 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Increment_140544a60(void* self)
{
    ++Field<u32>(self, 0xb4);
}

// @decomp va=0x140544a90 symbol=CMatSystemSurface_Check_140544a90 status=matched name=CMatSystemSurface::vfunc_51 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_Check_140544a90(const void* self)
{
    return Field<u32>(self, 0xb4) != 0;
}

// @decomp va=0x140544c00 symbol=CMatSystemSurface_Set_140544c00 status=matched name=CMatSystemSurface::vfunc_28 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Set_140544c00(void* self, u32 value)
{
    Field<u32>(self, 0x48) = value;
}

// @decomp va=0x140544c10 symbol=CMatSystemSurface_Copy_140544c10 status=matched name=CMatSystemSurface::vfunc_29 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Copy_140544c10(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x48);
}

// @decomp va=0x140545bb0 symbol=CMatSystemSurface_Read_140545bb0 status=matched name=CMatSystemSurface::vfunc_139 subsys=physics
extern "C" DECOMP_NOINLINE u8 CMatSystemSurface_Read_140545bb0(const void* self)
{
    return Field<u8>(self, 0x4c);
}

// @decomp va=0x1405468b0 symbol=CMatSystemSurface_Set_1405468b0 status=matched name=CMatSystemSurface::vfunc_186 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Set_1405468b0(void*, u8 value)
{
    g_Field_14171C19B = value;
}

// @decomp va=0x140548880 symbol=CMatSystemSurface_Set_140548880 status=matched name=CMatSystemSurface::vfunc_69 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Set_140548880(void* self, u8 value)
{
    Field<u8>(self, 0x120) = value;
}

// @decomp va=0x1405489b0 symbol=CMatSystemSurface_ReadBits_1405489b0 status=matched name=CMatSystemSurface::vfunc_212 subsys=physics
extern "C" DECOMP_NOINLINE u8 CMatSystemSurface_ReadBits_1405489b0(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x10140) >> 7));
}

// @decomp va=0x140549b30 symbol=CMatSystemSurface_Set_140549b30 status=matched name=CMatSystemSurface::vfunc_180 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_Set_140549b30(void*, u8 value)
{
    g_Field_14D4108BE = value;
}

// @decomp va=0x14054cfa0 symbol=Physics_Read_14054cfa0 status=matched name=shared_vfunc_54cfa0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_14054cfa0(const void* self)
{
    return Field<u32>(self, 0x2c);
}

// @decomp va=0x1405935b0 symbol=CVPhysicsParse_Check_1405935b0 status=matched name=CVPhysicsParse::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE bool CVPhysicsParse_Check_1405935b0(const void* self)
{
    return Field<u64>(self, 8) == 0;
}

// @decomp va=0x140597c00 symbol=CCvar_ReadNested_140597c00 status=matched name=CCvar::CCVarIteratorInternal::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE u64 CCvar_ReadNested_140597c00(const void* self)
{
    return Field<u64>(Field<void*>(self, 0x20), 8);
}

// @decomp va=0x140598fd0 symbol=CCvar_Read_140598fd0 status=matched name=CCvar::GetConsoleDisplayFuncCount subsys=physics
extern "C" DECOMP_NOINLINE u32 CCvar_Read_140598fd0(const void* self)
{
    return Field<u32>(self, 0x40);
}

// @decomp va=0x14059f230 symbol=CProcess_Address_14059f230 status=matched name=CProcess::GetStdout subsys=physics
extern "C" DECOMP_NOINLINE void* CProcess_Address_14059f230(void* self)
{
    return static_cast<byte*>(self) + 0x68;
}

// @decomp va=0x1405a3230 symbol=CVTFTexture_ReadBits_1405a3230 status=matched name=CVTFTexture::vfunc_31 subsys=physics
extern "C" DECOMP_NOINLINE u8 CVTFTexture_ReadBits_1405a3230(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x30) >> 0xe) & 1);
}

// @decomp va=0x1405a3240 symbol=CVTFTexture_ReadBits_1405a3240 status=matched name=CVTFTexture::vfunc_32 subsys=physics
extern "C" DECOMP_NOINLINE u8 CVTFTexture_ReadBits_1405a3240(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x30) >> 7) & 1);
}

// @decomp va=0x1405a3270 symbol=CVTFTexture_Address_1405a3270 status=matched name=CVTFTexture::vfunc_30 subsys=physics
extern "C" DECOMP_NOINLINE void* CVTFTexture_Address_1405a3270(void* self)
{
    return static_cast<byte*>(self) + 0x40;
}

// @decomp va=0x1405a3280 symbol=CVTFTexture_Read_1405a3280 status=matched name=CVTFTexture::vfunc_27 subsys=physics
extern "C" DECOMP_NOINLINE u32 CVTFTexture_Read_1405a3280(const void* self)
{
    return Field<u32>(self, 0x5c);
}

// @decomp va=0x1405a3290 symbol=Physics_Read_1405a3290 status=matched name=shared_vfunc_5a3290 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a3290(const void* self)
{
    return Field<u32>(self, 0x58);
}

// @decomp va=0x1405a9320 symbol=Physics_Address_1405a9320 status=matched name=shared_vfunc_5a9320 subsys=physics
extern "C" DECOMP_NOINLINE void* Physics_Address_1405a9320(void* self)
{
    return static_cast<byte*>(self) - 0x10;
}

// @decomp va=0x1405a9470 symbol=Physics_Read_1405a9470 status=matched name=shared_vfunc_5a9470 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9470(const void* self)
{
    return Field<u32>(self, 0x378);
}

// @decomp va=0x1405a94a0 symbol=C_PhysPropClientside_Read_1405a94a0 status=matched name=C_PhysPropClientside::vfunc_263 subsys=physics
extern "C" DECOMP_NOINLINE u32 C_PhysPropClientside_Read_1405a94a0(const void* self)
{
    return Field<u32>(self, 0x3e0);
}

// @decomp va=0x1405a94b0 symbol=Physics_Read_1405a94b0 status=matched name=sub_1405a94b0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a94b0(const void* self)
{
    return Field<u32>(self, 0x510);
}

// @decomp va=0x1405a94c0 symbol=LSXRequest_Read_1405a94c0 status=matched name=LSXRequest::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE u32 LSXRequest_Read_1405a94c0(const void* self)
{
    return Field<u32>(self, 0x170);
}

// @decomp va=0x1405a94d0 symbol=Physics_Read_1405a94d0 status=matched name=sub_1405a94d0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a94d0(const void* self)
{
    return Field<u32>(self, 0x174);
}

// @decomp va=0x1405a9620 symbol=Physics_Read_1405a9620 status=matched name=shared_vfunc_5a9620 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9620(const void* self)
{
    return Field<u32>(self, 0x7ac);
}

// @decomp va=0x1405a9a30 symbol=Physics_Read_1405a9a30 status=matched name=sub_1405a9a30 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9a30(void*)
{
    return g_Field_14171FB20;
}

// @decomp va=0x1405a9a90 symbol=Physics_Read_1405a9a90 status=matched name=sub_1405a9a90 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9a90(const void* self)
{
    return Field<u32>(self, 0xf2c);
}

// @decomp va=0x1405a9aa0 symbol=Physics_Read_1405a9aa0 status=matched name=shared_vfunc_5a9aa0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9aa0(const void* self)
{
    return Field<u32>(self, 0xe38);
}

// @decomp va=0x1405a9ac0 symbol=Physics_Read_1405a9ac0 status=matched name=shared_vfunc_5a9ac0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9ac0(const void* self)
{
    return Field<u32>(self, 0xe40);
}

// @decomp va=0x1405a9ad0 symbol=Physics_Read_1405a9ad0 status=matched name=shared_vfunc_5a9ad0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9ad0(const void* self)
{
    return Field<u32>(self, 0xe44);
}

// @decomp va=0x1405a9ae0 symbol=Physics_Read_1405a9ae0 status=matched name=sub_1405a9ae0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9ae0(const void* self)
{
    return Field<u32>(self, 0xe58);
}

// @decomp va=0x1405a9b50 symbol=Physics_Set_1405a9b50 status=matched name=sub_1405a9b50 subsys=physics
extern "C" DECOMP_NOINLINE void Physics_Set_1405a9b50(void* self)
{
    Field<u16>(self, 0x3c) |= 4;
}

// @decomp va=0x1405a9b60 symbol=Physics_Read_1405a9b60 status=matched name=shared_vfunc_5a9b60 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405a9b60(const void* self)
{
    return Field<u32>(self, 0xe50);
}

// @decomp va=0x1405a9c80 symbol=Physics_Constant_1405a9c80 status=cleaned name=shared_vfunc_5a9c80 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Constant_1405a9c80(void*)
{
    return 0x201420bu;
}

// @decomp va=0x1405a9c90 symbol=CLoadingDisc_Set_1405a9c90 status=matched name=CLoadingDisc::Create subsys=physics
extern "C" DECOMP_NOINLINE void CLoadingDisc_Set_1405a9c90(void* self, u64 value)
{
    Field<u64>(self, 0x18) = value;
}

// @decomp va=0x1405aa040 symbol=Physics_Check_1405aa040 status=matched name=sub_1405aa040 subsys=physics
extern "C" DECOMP_NOINLINE bool Physics_Check_1405aa040(const void* self)
{
    return Field<s32>(self, 0x1a48) > 0;
}

// @decomp va=0x1405aa060 symbol=Physics_Check_1405aa060 status=matched name=sub_1405aa060 subsys=physics
extern "C" DECOMP_NOINLINE bool Physics_Check_1405aa060(const void* self)
{
    return Field<u8>(self, 0x452) == 0xc;
}

// @decomp va=0x1405aa110 symbol=C_Player_Read_1405aa110 status=matched name=C_Player::vfunc_145 subsys=physics
extern "C" DECOMP_NOINLINE u32 C_Player_Read_1405aa110(const void* self)
{
    return Field<u32>(self, 0x18c4);
}

// @decomp va=0x1405aa120 symbol=Physics_Read_1405aa120 status=matched name=sub_1405aa120 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405aa120(const void* self)
{
    return Field<u32>(self, 0x319c);
}

// @decomp va=0x1405aa140 symbol=C_Player_Read_1405aa140 status=matched name=C_Player::vfunc_31 subsys=physics
extern "C" DECOMP_NOINLINE u32 C_Player_Read_1405aa140(const void* self)
{
    return Field<u32>(self, 0x2fc8);
}

// @decomp va=0x1405aa170 symbol=Physics_Read_1405aa170 status=matched name=sub_1405aa170 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405aa170(const void* self)
{
    return Field<u32>(self, 0x1c08);
}

// @decomp va=0x1405aa1c0 symbol=Physics_Read_1405aa1c0 status=matched name=sub_1405aa1c0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405aa1c0(const void* self)
{
    return Field<u32>(self, 0x1c28);
}

// @decomp va=0x1405aa1d0 symbol=Physics_Read_1405aa1d0 status=matched name=sub_1405aa1d0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405aa1d0(const void* self)
{
    return Field<u32>(self, 0x1c14);
}

// @decomp va=0x1405ace20 symbol=Physics_Read_1405ace20 status=matched name=sub_1405ace20 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405ace20(const void* self)
{
    return Field<u32>(self, 0xd68);
}

// @decomp va=0x1405b90c0 symbol=Physics_Set_1405b90c0 status=matched name=sub_1405b90c0 subsys=physics
extern "C" DECOMP_NOINLINE void Physics_Set_1405b90c0(void* self, u32 value)
{
    Field<u32>(self, 0x13d0) = value;
}

// @decomp va=0x1405b90d0 symbol=Physics_Read_1405b90d0 status=matched name=sub_1405b90d0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405b90d0(const void* self)
{
    return Field<u32>(self, 0x13d0);
}

// @decomp va=0x1405b90e0 symbol=Physics_Read_1405b90e0 status=matched name=sub_1405b90e0 subsys=physics
extern "C" DECOMP_NOINLINE u32 Physics_Read_1405b90e0(const void* self)
{
    return Field<u32>(self, 0x13cc);
}
