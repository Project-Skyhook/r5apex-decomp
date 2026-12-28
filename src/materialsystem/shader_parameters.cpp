// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

struct ShaderParamInfo
{
    const char* name;
    int type;
    u32 flags;
    const char* defaultValue;
    const char* help;
    u64 reserved;
};
static_assert(sizeof(ShaderParamInfo) == 40, "Shader parameter stride");

// The first eight entries are shared by every shader.
constexpr int kCommonParamCount = 8;
extern const ShaderParamInfo g_commonShaderParams[kCommonParamCount]; // 0x14130af60

template<const ShaderParamInfo* Params>
static FORCEINLINE const ShaderParamInfo* GetShaderParam(int index)
{
    if (index < kCommonParamCount)
        return &g_commonShaderParams[index];
    return &Params[index - kCommonParamCount];
}

extern const ShaderParamInfo g_BasicShaderParams[]; // 0x14d403230

// @decomp va=0x14041b520 symbol=Basic_CShader_GetParam status=cleaned name=Basic::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Basic_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_BasicShaderParams>(index);
}

extern const ShaderParamInfo g_BikShaderParams[]; // 0x14d4034e0

// @decomp va=0x14041c1d0 symbol=Bik_CShader_GetParam status=cleaned name=Bik::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Bik_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_BikShaderParams>(index);
}

extern const ShaderParamInfo g_BlackShaderParams[]; // 0x14d403580

// @decomp va=0x14041c4f0 symbol=Black_CShader_GetParam status=cleaned name=Black::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Black_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_BlackShaderParams>(index);
}

extern const ShaderParamInfo g_BlurFilterShaderParams[]; // 0x14d4035d0

// @decomp va=0x14041c6c0 symbol=BlurFilter_CShader_GetParam status=cleaned name=BlurFilter::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* BlurFilter_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_BlurFilterShaderParams>(index);
}

extern const ShaderParamInfo g_BoxFilterComputeShaderParams[]; // 0x14d4036f0

// @decomp va=0x14041cda0 symbol=BoxFilterCompute_CShader_GetParam status=cleaned name=BoxFilterCompute::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* BoxFilterCompute_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_BoxFilterComputeShaderParams>(index);
}

extern const ShaderParamInfo g_DebugDrawEnvmapMaskShaderParams[]; // 0x14d4035a8

// @decomp va=0x14041d3f0 symbol=DebugDrawEnvmapMask_CShader_GetParam status=cleaned name=DebugDrawEnvmapMask::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* DebugDrawEnvmapMask_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_DebugDrawEnvmapMaskShaderParams>(index);
}

extern const ShaderParamInfo g_DecalModulateShaderParams[]; // 0x14d4038b0

// @decomp va=0x14041d670 symbol=DecalModulate_CShader_GetParam status=cleaned name=DecalModulate::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* DecalModulate_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_DecalModulateShaderParams>(index);
}

extern const ShaderParamInfo g_DepthWriteShaderParams[]; // 0x14d403980

// @decomp va=0x14041da00 symbol=DepthWrite_CShader_GetParam status=cleaned name=DepthWrite::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* DepthWrite_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_DepthWriteShaderParams>(index);
}

extern const ShaderParamInfo g_DoFBlurFilterComputeShaderParams[]; // 0x14d403a50

// @decomp va=0x14041e4c0 symbol=DoFBlurFilterCompute_CShader_GetParam status=cleaned name=DoFBlurFilterCompute::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* DoFBlurFilterCompute_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_DoFBlurFilterComputeShaderParams>(index);
}

extern const ShaderParamInfo g_Downsample4x4ShaderParams[]; // 0x14d403b68

// @decomp va=0x14041eac0 symbol=Downsample4x4_CShader_GetParam status=cleaned name=Downsample4x4::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Downsample4x4_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_Downsample4x4ShaderParams>(index);
}

extern const ShaderParamInfo g_Downsample_bloomShaderParams[]; // 0x14d403b90

// @decomp va=0x14041ecc0 symbol=Downsample_bloom_CShader_GetParam status=cleaned name=Downsample_bloom::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Downsample_bloom_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_Downsample_bloomShaderParams>(index);
}

extern const ShaderParamInfo g_DownsampleShaderParams[]; // 0x14d403cd0

// @decomp va=0x14041f110 symbol=Downsample_CShader_GetParam status=cleaned name=Downsample::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Downsample_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_DownsampleShaderParams>(index);
}

extern const ShaderParamInfo g_EdgeShaderParams[]; // 0x14d403d00

// @decomp va=0x14041f5d0 symbol=Edge_CShader_GetParam status=cleaned name=Edge::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Edge_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_EdgeShaderParams>(index);
}

extern const ShaderParamInfo g_Engine_PostShaderParams[]; // 0x14d403e90

// @decomp va=0x14041fac0 symbol=Engine_Post_CShader_GetParam status=cleaned name=Engine_Post::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Engine_Post_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_Engine_PostShaderParams>(index);
}

extern const ShaderParamInfo g_ExposureAdaptationShaderParams[]; // 0x14d4043e0

// @decomp va=0x140420cd0 symbol=ExposureAdaptation_CShader_GetParam status=cleaned name=ExposureAdaptation::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* ExposureAdaptation_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_ExposureAdaptationShaderParams>(index);
}

extern const ShaderParamInfo g_FrameColorComputeShaderParams[]; // 0x14d4044d0

// @decomp va=0x140420f40 symbol=FrameColorCompute_CShader_GetParam status=cleaned name=FrameColorCompute::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* FrameColorCompute_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_FrameColorComputeShaderParams>(index);
}

extern const ShaderParamInfo g_LogluminanceShaderParams[]; // 0x14d4043b8

// @decomp va=0x140421320 symbol=Logluminance_CShader_GetParam status=cleaned name=Logluminance::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Logluminance_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_LogluminanceShaderParams>(index);
}

extern const ShaderParamInfo g_ModulateShaderParams[]; // 0x14d404570

// @decomp va=0x1404214d0 symbol=Modulate_CShader_GetParam status=cleaned name=Modulate::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Modulate_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_ModulateShaderParams>(index);
}

extern const ShaderParamInfo g_OcclusionShaderParams[]; // 0x14d4044a8

// @decomp va=0x140421860 symbol=Occlusion_CShader_GetParam status=cleaned name=Occlusion::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Occlusion_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_OcclusionShaderParams>(index);
}

extern const ShaderParamInfo g_RefractShaderParams[]; // 0x14d4045d0

// @decomp va=0x140421a90 symbol=Refract_CShader_GetParam status=cleaned name=Refract::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Refract_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_RefractShaderParams>(index);
}

extern const ShaderParamInfo g_screenspace_generalShaderParams[]; // 0x14d404ad0

// @decomp va=0x140422e40 symbol=screenspace_general_CShader_GetParam status=cleaned name=screenspace_general::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* screenspace_general_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_screenspace_generalShaderParams>(index);
}

extern const ShaderParamInfo g_SkyShaderParams[]; // 0x14d405390

// @decomp va=0x140423980 symbol=Sky_CShader_GetParam status=cleaned name=Sky::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Sky_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_SkyShaderParams>(index);
}

extern const ShaderParamInfo g_SpriteShaderParams[]; // 0x14d4053e0

// @decomp va=0x140423f40 symbol=Sprite_CShader_GetParam status=cleaned name=Sprite::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Sprite_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_SpriteShaderParams>(index);
}

extern const ShaderParamInfo g_TSAAShaderParams[]; // 0x14d4054d0

// @decomp va=0x1404248f0 symbol=TSAA_CShader_GetParam status=cleaned name=TSAA::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* TSAA_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_TSAAShaderParams>(index);
}

extern const ShaderParamInfo g_UnlitTwoTextureShaderParams[]; // 0x14d4055f0

// @decomp va=0x140424ef0 symbol=UnlitTwoTexture_CShader_GetParam status=cleaned name=UnlitTwoTexture::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* UnlitTwoTexture_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_UnlitTwoTextureShaderParams>(index);
}

extern const ShaderParamInfo g_VisQueryShaderParams[]; // 0x14d405368

// @decomp va=0x140425ca0 symbol=VisQuery_CShader_GetParam status=cleaned name=VisQuery::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* VisQuery_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_VisQueryShaderParams>(index);
}

extern const ShaderParamInfo g_WaterShaderParams[]; // 0x14d405cd0

// @decomp va=0x140425eb0 symbol=Water_CShader_GetParam status=cleaned name=Water::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* Water_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_WaterShaderParams>(index);
}

extern const ShaderParamInfo g_WriteZShaderParams[]; // 0x14d405ca8

// @decomp va=0x140426fd0 symbol=WriteZ_CShader_GetParam status=cleaned name=WriteZ::CShader::vfunc_2 subsys=rendering
extern "C" DECOMP_NOINLINE const ShaderParamInfo* WriteZ_CShader_GetParam(const void*, int index)
{
    return GetShaderParam<g_WriteZShaderParams>(index);
}
