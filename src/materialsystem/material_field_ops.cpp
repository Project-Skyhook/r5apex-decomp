// Material system and render context field accessors and constant shader stubs
#include "tier0/platform.h"
#include <intrin.h>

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

extern byte g_Field_141985E28[];
extern u32 g_Field_14C1DB0D8;
extern u32 g_Field_14C1DF2D8;
extern u32 g_Field_14C1DF2DC;
extern u32 g_Field_14C1DF3A0;
extern u32 g_Field_14C1DF3A4;
extern u32 g_Field_14D3FC4CC;
extern u32 g_Field_14D3FD068;
extern u32 g_Field_14D3FD06C;
extern u32 g_Field_14D4034D8;
extern u32 g_Field_14D4036E8;
extern u32 g_Field_14D403CF8;
extern u32 g_Field_14D403CFC;
extern u32 g_Field_14D4045C0;
extern u32 g_Field_14D4045C4;
extern u32 g_Field_14D4045C8;
extern u32 g_Field_14D4045CC;
extern u32 g_Field_14D4055E8;
extern u32 g_Field_14D4055EC;
extern u32 g_Field_1671FCFF8;
extern u64 g_Field_14C199FB8;
extern u8 g_Field_14172DCCC;
extern u8 g_Field_14172DCCD;
extern u8 g_Field_167171C4B;

// @decomp va=0x1403c2500 symbol=CMaterialSystem_Read_1403c2500 status=cleaned name=CMaterialSystem::vfunc_132 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CMaterialSystem_Read_1403c2500(const void* self)
{
    return Field<u8>(self, 0x9f4);
}

// @decomp va=0x1403c28f0 symbol=CMaterialSystem_Read_1403c28f0 status=cleaned name=CMaterialSystem::vfunc_74 subsys=rendering
extern "C" DECOMP_NOINLINE u32 CMaterialSystem_Read_1403c28f0(void*)
{
    return g_Field_14C1DF2D8;
}

// @decomp va=0x1403cd210 symbol=CMatQueuedRenderContext_Read_1403cd210 status=cleaned name=CMatQueuedRenderContext::vfunc_165 subsys=rendering
extern "C" DECOMP_NOINLINE u32 CMatQueuedRenderContext_Read_1403cd210(const void* self)
{
    return Field<u32>(self, 0x10c);
}

// @decomp va=0x1403cef10 symbol=CMatQueuedRenderContext_Constant_1403cef10 status=cleaned name=CMatQueuedRenderContext::vfunc_152 subsys=rendering
extern "C" DECOMP_NOINLINE u32 CMatQueuedRenderContext_Constant_1403cef10(void*)
{
    return 0x20000u;
}

// @decomp va=0x1403d0690 symbol=CMatRenderContext_Set_1403d0690 status=cleaned name=CMatRenderContext::vfunc_82 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Set_1403d0690(void*)
{
    --g_Field_1671FCFF8;
}

// @decomp va=0x1403d0ca0 symbol=CMatRenderContext_Set_1403d0ca0 status=cleaned name=CMatRenderContext::vfunc_5 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Set_1403d0ca0(void*, u64 value)
{
    g_Field_14C199FB8 = value;
}

// @decomp va=0x1403d1e90 symbol=CMatRenderContext_Set_1403d1e90 status=cleaned name=CMatRenderContext::vfunc_161 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Set_1403d1e90(void*, void*, u8 value)
{
    g_Field_167171C4B = value;
}

// @decomp va=0x1403d2a90 symbol=CMatRenderContextBase_At_1403d2a90 status=cleaned name=CMatRenderContextBase::vfunc_50 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContextBase_At_1403d2a90(void* self, u64 value, int index)
{
    reinterpret_cast<u64*>(static_cast<byte*>(self) + 0x30)[index] = value;
}

// @decomp va=0x1403d2aa0 symbol=CMatQueuedRenderContext_At_1403d2aa0 status=cleaned name=CMatQueuedRenderContext::vfunc_51 subsys=rendering
extern "C" DECOMP_NOINLINE u64 CMatQueuedRenderContext_At_1403d2aa0(const void* self, int index)
{
    return reinterpret_cast<const u64*>(static_cast<const byte*>(self) + 0x30)[index];
}

// @decomp va=0x1403d2b70 symbol=CMatQueuedRenderContext_Set_1403d2b70 status=cleaned name=CMatQueuedRenderContext::vfunc_201 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatQueuedRenderContext_Set_1403d2b70(void*)
{
    ++g_Field_14C1DB0D8;
}

// @decomp va=0x1403d3840 symbol=CMatRenderContext_Set_1403d3840 status=cleaned name=CMatRenderContext::vfunc_14 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Set_1403d3840(void*, u8 value)
{
    g_Field_14172DCCC = value;
}

// @decomp va=0x1403d3850 symbol=CMatRenderContext_Set_1403d3850 status=cleaned name=CMatRenderContext::vfunc_15 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_Set_1403d3850(void*, u8 value)
{
    g_Field_14172DCCD = value;
}

// @decomp va=0x1403d5510 symbol=CTexture_ReadBits_1403d5510 status=cleaned name=CTexture::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CTexture_ReadBits_1403d5510(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x18) >> 0xb) & 1);
}

// @decomp va=0x1403d5570 symbol=CReferenceToHandleTexture_Increment_1403d5570 status=cleaned name=CReferenceToHandleTexture::vfunc_14 subsys=rendering
extern "C" DECOMP_NOINLINE void CReferenceToHandleTexture_Increment_1403d5570(void* self)
{
    ++Field<u32>(self, 0x14);
}

// @decomp va=0x1403d5580 symbol=CReferenceToHandleTexture_Decrement_1403d5580 status=cleaned name=CReferenceToHandleTexture::vfunc_15 subsys=rendering
extern "C" DECOMP_NOINLINE void CReferenceToHandleTexture_Decrement_1403d5580(void* self)
{
    --Field<u32>(self, 0x14);
}

// @decomp va=0x1403d55b0 symbol=CReferenceToHandleTexture_Read_1403d55b0 status=cleaned name=CReferenceToHandleTexture::vfunc_43 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CReferenceToHandleTexture_Read_1403d55b0(const void* self)
{
    return Field<u16>(self, 0x10);
}

// @decomp va=0x1403d7880 symbol=CTexture_Read_1403d7880 status=cleaned name=CTexture::vfunc_1 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_Read_1403d7880(const void* self)
{
    return Field<u16>(self, 0x28);
}

// @decomp va=0x1403d7890 symbol=CTexture_Read_1403d7890 status=cleaned name=CTexture::vfunc_21 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_Read_1403d7890(const void* self)
{
    return Field<u16>(self, 0x2c);
}

// @decomp va=0x1403d78a0 symbol=CTexture_Read_1403d78a0 status=cleaned name=CTexture::vfunc_22 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_Read_1403d78a0(const void* self)
{
    return Field<u16>(self, 0x34);
}

// @decomp va=0x1403d78b0 symbol=CTexture_Read_1403d78b0 status=cleaned name=CTexture::vfunc_5 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_Read_1403d78b0(const void* self)
{
    return Field<u16>(self, 0x38);
}

// @decomp va=0x1403d78d0 symbol=CTexture_ReadBits_1403d78d0 status=cleaned name=CTexture::vfunc_27 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CTexture_ReadBits_1403d78d0(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x14) >> 7) & 1);
}

// @decomp va=0x1403d78e0 symbol=CTexture_ReadBits_1403d78e0 status=cleaned name=CTexture::vfunc_26 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CTexture_ReadBits_1403d78e0(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x14) >> 0xe) & 1);
}

// @decomp va=0x1403d7920 symbol=CTexture_ReadBits_1403d7920 status=cleaned name=CTexture::vfunc_28 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CTexture_ReadBits_1403d7920(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x14) >> 0xb) & 1);
}

// @decomp va=0x1403d7940 symbol=CTexture_ReadBits_1403d7940 status=cleaned name=CTexture::vfunc_19 subsys=rendering
extern "C" DECOMP_NOINLINE u8 CTexture_ReadBits_1403d7940(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x18) & 1);
}

// @decomp va=0x1403d7950 symbol=CTexture_Check_1403d7950 status=cleaned name=CTexture::vfunc_20 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_Check_1403d7950(const void* self)
{
    return Field<u16>(self, 0x2c) > 1;
}

// @decomp va=0x1403dab10 symbol=CTexture_GetField_1403DAB10 status=cleaned name=CTexture::vfunc_6 subsys=rendering
extern "C" DECOMP_NOINLINE u16 CTexture_GetField_1403DAB10(const void* self)
{
    return Field<u16>(self, 0x2e);
}

// @decomp va=0x1403dab00 symbol=CTexture_Check_1403dab00 status=cleaned name=CTexture::vfunc_29 subsys=rendering
extern "C" DECOMP_NOINLINE bool CTexture_Check_1403dab00(const void* self)
{
    return Field<u16>(self, 0x2e) > 0;
}

// @decomp va=0x1403df860 symbol=Material_Address_1403df860 status=cleaned name=MaterialSystem::GetGlobalPtr subsys=rendering
extern "C" DECOMP_NOINLINE void* Material_Address_1403df860(void*)
{
    return g_Field_141985E28;
}

// @decomp va=0x1403e0dd0 symbol=CMaterialSystem_Set_1403e0dd0 status=cleaned name=CMaterialSystem::vfunc_169 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_Set_1403e0dd0(void*)
{
    --g_Field_14C1DF3A4;
}

// @decomp va=0x1403e0de0 symbol=CMaterialSystem_Set_1403e0de0 status=cleaned name=CMaterialSystem::vfunc_170 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_Set_1403e0de0(void*, u32 value)
{
    g_Field_14C1DF2DC = value;
}

// @decomp va=0x1403e0df0 symbol=CMaterialSystem_Set_1403e0df0 status=cleaned name=CMaterialSystem::vfunc_171 subsys=rendering
extern "C" DECOMP_NOINLINE void CMaterialSystem_Set_1403e0df0(void*, u32 value)
{
    g_Field_14C1DF3A0 = value;
}

// @decomp va=0x140416850 symbol=Material_Constant_140416850 status=cleaned name=shared_vfunc_416850 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Material_Constant_140416850(void*)
{
    return 0x4000u;
}

// @decomp va=0x140416860 symbol=Material_Constant_140416860 status=cleaned name=shared_vfunc_416860 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Material_Constant_140416860(void*)
{
    return 0x1000u;
}

// @decomp va=0x140416870 symbol=HardwareConfigDX11_Constant_140416870 status=cleaned name=HardwareConfigDX11::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE u32 HardwareConfigDX11_Constant_140416870(void*)
{
    return 0x6eu;
}

// @decomp va=0x14041b500 symbol=Basic_GetName_14041b500 status=cleaned name=Basic::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Basic_GetName_14041b500(void*)
{
    return "Basic";
}

// @decomp va=0x14041b510 symbol=Basic_Read_14041b510 status=cleaned name=Basic::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Basic_Read_14041b510(void*)
{
    return g_Field_14D3FC4CC;
}

// @decomp va=0x14041c100 symbol=Basic_GetName_14041c100 status=cleaned name=Basic::BasicForceWireframe::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Basic_GetName_14041c100(void*)
{
    return "BasicForceWireframe";
}

// @decomp va=0x14041c110 symbol=Basic_Read_14041c110 status=cleaned name=Basic::BasicForceWireframe::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Basic_Read_14041c110(void*)
{
    return g_Field_14D3FD068;
}

// @decomp va=0x14041c1b0 symbol=Bik_GetName_14041c1b0 status=cleaned name=Bik::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Bik_GetName_14041c1b0(void*)
{
    return "Bik";
}

// @decomp va=0x14041c1c0 symbol=Bik_Read_14041c1c0 status=cleaned name=Bik::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Bik_Read_14041c1c0(void*)
{
    return g_Field_14D3FD06C;
}

// @decomp va=0x14041c4d0 symbol=Black_GetName_14041c4d0 status=cleaned name=Black::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Black_GetName_14041c4d0(void*)
{
    return "Black";
}

// @decomp va=0x14041c4e0 symbol=Black_Read_14041c4e0 status=cleaned name=Black::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Black_Read_14041c4e0(void*)
{
    return g_Field_14D4034D8;
}

// @decomp va=0x14041c6b0 symbol=BlurFilter_GetName_14041c6b0 status=cleaned name=BlurFilter::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* BlurFilter_GetName_14041c6b0(void*)
{
    return "BlurFilter";
}

// @decomp va=0x14041cd90 symbol=BoxFilterCompute_GetName_14041cd90 status=cleaned name=BoxFilterCompute::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* BoxFilterCompute_GetName_14041cd90(void*)
{
    return "BoxFilterCompute";
}

// @decomp va=0x14041d3e0 symbol=DebugDrawEnvmapMask_GetName_14041d3e0 status=cleaned name=DebugDrawEnvmapMask::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* DebugDrawEnvmapMask_GetName_14041d3e0(void*)
{
    return "DebugDrawEnvmapMask";
}

// @decomp va=0x14041d650 symbol=DecalModulate_GetName_14041d650 status=cleaned name=DecalModulate::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* DecalModulate_GetName_14041d650(void*)
{
    return "DecalModulate";
}

// @decomp va=0x14041d660 symbol=DecalModulate_Read_14041d660 status=cleaned name=DecalModulate::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DecalModulate_Read_14041d660(void*)
{
    return g_Field_14D4036E8;
}

// @decomp va=0x14041d9f0 symbol=DepthWrite_GetName_14041d9f0 status=cleaned name=DepthWrite::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* DepthWrite_GetName_14041d9f0(void*)
{
    return "DepthWrite";
}

// @decomp va=0x14041e4b0 symbol=DoFBlurFilterCompute_GetName_14041e4b0 status=cleaned name=DoFBlurFilterCompute::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* DoFBlurFilterCompute_GetName_14041e4b0(void*)
{
    return "DoFBlurFilterCompute";
}

// @decomp va=0x14041eab0 symbol=Downsample4x4_GetName_14041eab0 status=cleaned name=Downsample4x4::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Downsample4x4_GetName_14041eab0(void*)
{
    return "Downsample4x4";
}

// @decomp va=0x14041ecb0 symbol=Downsample_bloom_GetName_14041ecb0 status=cleaned name=Downsample_bloom::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Downsample_bloom_GetName_14041ecb0(void*)
{
    return "Downsample_bloom";
}

// @decomp va=0x14041f100 symbol=Downsample_GetName_14041f100 status=cleaned name=Downsample::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Downsample_GetName_14041f100(void*)
{
    return "Downsample";
}

// @decomp va=0x14041f5c0 symbol=Edge_GetName_14041f5c0 status=cleaned name=Edge::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Edge_GetName_14041f5c0(void*)
{
    return "Edge";
}

// @decomp va=0x14041faa0 symbol=Engine_Post_GetName_14041faa0 status=cleaned name=Engine_Post::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Engine_Post_GetName_14041faa0(void*)
{
    return "Engine_Post";
}

// @decomp va=0x14041fab0 symbol=Engine_Post_Read_14041fab0 status=cleaned name=Engine_Post::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Engine_Post_Read_14041fab0(void*)
{
    return g_Field_14D403CF8;
}

// @decomp va=0x14041fb00 symbol=Engine_Post_Constant_14041fb00 status=cleaned name=Engine_Post::CShader::vfunc_9 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Engine_Post_Constant_14041fb00(void*)
{
    return 0x150u;
}

// @decomp va=0x140420cc0 symbol=ExposureAdaptation_GetName_140420cc0 status=cleaned name=ExposureAdaptation::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* ExposureAdaptation_GetName_140420cc0(void*)
{
    return "ExposureAdaptation";
}

// @decomp va=0x140420f30 symbol=FrameColorCompute_GetName_140420f30 status=cleaned name=FrameColorCompute::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* FrameColorCompute_GetName_140420f30(void*)
{
    return "FrameColorCompute";
}

// @decomp va=0x140421310 symbol=Logluminance_GetName_140421310 status=cleaned name=Logluminance::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Logluminance_GetName_140421310(void*)
{
    return "Logluminance";
}

// @decomp va=0x1404214b0 symbol=Modulate_GetName_1404214b0 status=cleaned name=Modulate::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Modulate_GetName_1404214b0(void*)
{
    return "Modulate";
}

// @decomp va=0x1404214c0 symbol=Modulate_Read_1404214c0 status=cleaned name=Modulate::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Modulate_Read_1404214c0(void*)
{
    return g_Field_14D403CFC;
}

// @decomp va=0x140421850 symbol=Occlusion_GetName_140421850 status=cleaned name=Occlusion::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Occlusion_GetName_140421850(void*)
{
    return "Occlusion";
}

// @decomp va=0x140421a70 symbol=Refract_GetName_140421a70 status=cleaned name=Refract::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Refract_GetName_140421a70(void*)
{
    return "Refract";
}

// @decomp va=0x140421a80 symbol=Refract_Read_140421a80 status=cleaned name=Refract::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Refract_Read_140421a80(void*)
{
    return g_Field_14D4045C0;
}

// @decomp va=0x140421ad0 symbol=LSXEnumeration_Constant_140421ad0 status=cleaned name=LSXEnumeration::vfunc_13 subsys=rendering
extern "C" DECOMP_NOINLINE u32 LSXEnumeration_Constant_140421ad0(void*)
{
    return 0xc0u;
}

// @decomp va=0x140422e30 symbol=screenspace_general_GetName_140422e30 status=cleaned name=screenspace_general::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* screenspace_general_GetName_140422e30(void*)
{
    return "screenspace_general";
}

// @decomp va=0x140423960 symbol=Sky_GetName_140423960 status=cleaned name=Sky::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Sky_GetName_140423960(void*)
{
    return "Sky";
}

// @decomp va=0x140423970 symbol=Sky_Read_140423970 status=cleaned name=Sky::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Sky_Read_140423970(void*)
{
    return g_Field_14D4045C4;
}

// @decomp va=0x140423f20 symbol=Sprite_GetName_140423f20 status=cleaned name=Sprite::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Sprite_GetName_140423f20(void*)
{
    return "Sprite";
}

// @decomp va=0x140423f30 symbol=Sprite_Read_140423f30 status=cleaned name=Sprite::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Sprite_Read_140423f30(void*)
{
    return g_Field_14D4045C8;
}

// @decomp va=0x1404248e0 symbol=TSAA_GetName_1404248e0 status=cleaned name=TSAA::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* TSAA_GetName_1404248e0(void*)
{
    return "TSAA";
}

// @decomp va=0x140424ec0 symbol=UnlitTwoTexture_GetName_140424ec0 status=cleaned name=UnlitTwoTexture::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* UnlitTwoTexture_GetName_140424ec0(void*)
{
    return "UnlitTwoTexture";
}

// @decomp va=0x140424ed0 symbol=UnlitTwoTexture_Read_140424ed0 status=cleaned name=UnlitTwoTexture::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 UnlitTwoTexture_Read_140424ed0(void*)
{
    return g_Field_14D4045CC;
}

// @decomp va=0x140424ee0 symbol=UnlitTwoTexture_Constant_140424ee0 status=cleaned name=UnlitTwoTexture::CShader::vfunc_1 subsys=rendering
extern "C" DECOMP_NOINLINE u32 UnlitTwoTexture_Constant_140424ee0(void*)
{
    return 0x33u;
}

// @decomp va=0x140424f30 symbol=UnlitTwoTexture_Constant_140424f30 status=cleaned name=UnlitTwoTexture::CShader::vfunc_8 subsys=rendering
extern "C" DECOMP_NOINLINE u32 UnlitTwoTexture_Constant_140424f30(void*)
{
    return 0xd0u;
}

// @decomp va=0x140425c80 symbol=VisQuery_GetName_140425c80 status=cleaned name=VisQuery::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* VisQuery_GetName_140425c80(void*)
{
    return "VisQuery";
}

// @decomp va=0x140425c90 symbol=VisQuery_Read_140425c90 status=cleaned name=VisQuery::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 VisQuery_Read_140425c90(void*)
{
    return g_Field_14D4055E8;
}

// @decomp va=0x140425e90 symbol=Water_GetName_140425e90 status=cleaned name=Water::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* Water_GetName_140425e90(void*)
{
    return "Water";
}

// @decomp va=0x140425ea0 symbol=Water_Read_140425ea0 status=cleaned name=Water::CShader::vfunc_3 subsys=rendering
extern "C" DECOMP_NOINLINE u32 Water_Read_140425ea0(void*)
{
    return g_Field_14D4055EC;
}

// @decomp va=0x140426fc0 symbol=WriteZ_GetName_140426fc0 status=cleaned name=WriteZ::CShader::vfunc_0 subsys=rendering
extern "C" DECOMP_NOINLINE const char* WriteZ_GetName_140426fc0(void*)
{
    return "WriteZ";
}

namespace
{
struct RenderReference
{
    void* methods;
    long references;
};

struct RenderSetting
{
    byte pad00[0x68];
    float value;
};

extern "C" RenderSetting* g_RenderSetting_141F034F8;
extern "C" u32 g_Dirty_141989D64;
extern "C" float g_RenderValue_141989EAC;
}

// @decomp va=0x140401910 symbol=ReleaseRenderReference_140401910 status=cleaned name=ReleaseRenderReference subsys=rendering
extern "C" DECOMP_NOINLINE RenderReference* ReleaseRenderReference_140401910(RenderReference* self)
{
    return _InterlockedDecrement(&self->references) == 0 ? self : nullptr;
}

// @decomp va=0x140410950 symbol=UpdateRenderValue_140410950 status=cleaned name=UpdateRenderValue subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateRenderValue_140410950()
{
    float value = g_RenderSetting_141F034F8->value;
    g_Dirty_141989D64 |= 4;
    g_RenderValue_141989EAC = value;
}
