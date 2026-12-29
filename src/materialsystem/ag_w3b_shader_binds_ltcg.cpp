// @decomp-ltcg
// Source Engine materialsystem: shader texture binding callbacks.
#include "tier0/platform.h"

namespace
{
extern "C" void ShaderTex_Helper_14041d120_ext();

static DECOMP_NOINLINE void BindShaderTex_14041d120(
    void* pCtx, s32 slot, s32 flags, u8 flag, u32 deadArg5)
{
    volatile u64 acc = reinterpret_cast<u64>(pCtx) + static_cast<u64>(slot) + static_cast<u64>(flags) + flag;
    if (acc == 0)
        ShaderTex_Helper_14041d120_ext();
    (void)deadArg5;
}
} // namespace

extern "C" __declspec(dllexport) void KeepBindShaderTex_14041d120(
    void* pCtx, s32 slot, s32 flags, u8 flag, u32 deadArg5)
{
    BindShaderTex_14041d120(pCtx, slot, flags, flag, deadArg5);
}

// @decomp va=0x14041d6c0 symbol=Shared_CShader_vfunc7_41d6c0 status=cleaned name=shared_vfunc_41d6c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Shared_CShader_vfunc7_41d6c0(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
}

// @decomp va=0x14041c700 symbol=BlurFilter_CShader_vfunc7 status=cleaned name=BlurFilter::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void BlurFilter_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80000, 1, 0);
}

// @decomp va=0x14041e500 symbol=DoFBlurFilterCompute_CShader_vfunc7 status=cleaned name=DoFBlurFilterCompute::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void DoFBlurFilterCompute_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
}

// @decomp va=0x140424f50 symbol=UnlitTwoTexture_CShader_vfunc7 status=cleaned name=UnlitTwoTexture::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void UnlitTwoTexture_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80010, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0x80010, 1, 0);
}

// @decomp va=0x140424930 symbol=TSAA_CShader_vfunc7 status=cleaned name=TSAA::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void TSAA_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0, 1, 0);
}

// @decomp va=0x14041c210 symbol=Bik_CShader_vfunc7 status=cleaned name=Bik::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void Bik_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 8, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 10, 0, 1, 0);
    BindShaderTex_14041d120(pCtx, 11, 0, 1, 0);
}

// @decomp va=0x14041fb30 symbol=EnginePost_CShader_vfunc7 status=cleaned name=Engine_Post::CShader::vfunc_7 subsys=rendering
extern "C" DECOMP_NOINLINE void EnginePost_CShader_vfunc7(void* self, void* pCtx)
{
    (void)self;
    BindShaderTex_14041d120(pCtx, 6, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 8, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 9, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 10, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 11, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 12, 0x80000, 1, 0);
    BindShaderTex_14041d120(pCtx, 13, 0x80000, 1, 0);
}
