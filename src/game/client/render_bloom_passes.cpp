// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Texture
{
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;
};

struct Material
{
    struct Methods
    {
        void* reserved[0x3a8 / 8];
        void (*SetTexture)(Material*, u16, Texture*);
        void (*SetInt)(Material*, u16, int);
        void (*SetFloat)(Material*, u16, float);
        void* reserved3c0;
        void (*SetVector2)(Material*, u16, float, float);
    }* methods;
};

struct RenderContext
{
    struct Methods
    {
        void* reserved;
        void (*Release)(RenderContext*);
        void* reserved10[4];
        void (*SetRenderTarget)(RenderContext*, Texture*);
        void* reserved38[(0x460 - 0x38) / 8];
        void (*DrawRectangle)(RenderContext*, Material*, int, int, int, int, bool, float, float, float, float, int, int, void*, int, int, float);
    }* methods;
};

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x3f0 / 8];
        RenderContext* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};

struct Setting
{
    byte reserved[0x68];
    float fvalue;
    int ivalue;
};

struct RenderContextRef
{
    RenderContext* context;
    FORCEINLINE explicit RenderContextRef(MaterialSystem* system)
        : context(system->methods->GetRenderContext(system)) {}
    FORCEINLINE ~RenderContextRef() { context->methods->Release(context); }
    FORCEINLINE void SetTarget(Texture* target) const { context->methods->SetRenderTarget(context, target); }
};

extern "C" MaterialSystem* g_Materials_14D40B378;

extern "C" Texture* g_rtFullFrameFB_168592DB0;
extern "C" Texture* g_rtSmallFB0_168590B48;
extern "C" Texture* g_rtSmallFB1_16859AC88;
extern "C" Texture* g_rtQuarterFB0_16859ACA8;
extern "C" Texture* g_rtQuarterFB1_168592D90;
extern "C" Texture* g_rtEighthFB0_168591370;
extern "C" Texture* g_rtSixteenthFB0_168592DB8;
extern "C" Texture* g_rtSixteenthFB1_168591B90;

extern "C" Material* g_mat_bloom_downsample_168592CF0;
extern "C" Material* g_mat_blurfilter_168592DA8;

extern "C" u16 g_basetexture_16859AC28;
extern "C" u16 g_downsampleMode_168590E80;
extern "C" u16 g_bloomScale_16859ACE0;
extern "C" u16 g_bloomThreshold_16859ABEC;
extern "C" u16 g_bloomKnee_168590DF8;

extern "C" u16 g_minUVs_16859AC84;
extern "C" u16 g_uvRangeWidth_168590B38;
extern "C" u16 g_basetexture_16859ACB4;
extern "C" u16 g_blurDirection_168592D18;
extern "C" u16 g_blurKernel_168592DC8;

extern "C" Setting* g_BloomThreshold_1422DFE98;
extern "C" Setting* g_BloomKnee_1422DEED8;
extern "C" Setting* g_BloomDownsampleScale_1422DE438;
extern "C" Setting* g_BloomSecondaryThreshold_1422E2728;
extern "C" Setting* g_BloomSixteenthScale_1422DFC98;

extern "C" bool IsPlayerInInterval_140766A60();
extern "C" bool OutsideActiveRing_140765E70();
extern "C" float GetRingBloom_140766110();
}

// @decomp va=0x140756de0 symbol=RenderBloomPasses_140756DE0 status=cleaned name=RenderBloomPasses subsys=client_entities
extern "C" DECOMP_NOINLINE void RenderBloomPasses_140756DE0(
    RenderContext* current, int x, int y, int width, int height, bool bOverrideBloom)
{
    auto* fb = g_rtFullFrameFB_168592DB0;
    const int fbW = fb->GetWidth();
    const int fbW4 = fbW / 4;
    auto* fbHeightQuery = reinterpret_cast<Texture*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(fb))));
    const int fbH = fbHeightQuery->GetHeight();
    const int fbH4 = fbH / 4;
    const int fbW16 = fbW4 / 4;
    const int fbH16 = fbH4 / 4;
    const int fbW32 = fbW4 / 8;

    const int w4 = width / 4;
    const int h4 = height / 4;
    const int w16 = w4 / 4;
    const int h16 = h4 / 4;
    const int w32 = w4 / 8;

    const int x4 = x / 4;
    const int y4 = y / 4;
    const int x16 = x4 / 4;
    const int y16 = y4 / 4;

    const float invFbW4 = 1.0f / static_cast<float>(fbW4);
    const float invFbH4 = 1.0f / static_cast<float>(fbH4);
    const float invFbW16 = 1.0f / static_cast<float>(fbW16);
    const float invFbH16 = 1.0f / static_cast<float>(fbH16);
    const float invFbW32 = 1.0f / static_cast<float>(fbW32);

    // Extract bright regions from quarter-resolution framebuffer
    {
        auto* target = g_rtSmallFB1_16859AC88;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_bloom_downsample_168592CF0->methods->SetTexture(g_mat_bloom_downsample_168592CF0, g_basetexture_16859AC28, g_rtSmallFB0_168590B48);
    g_mat_bloom_downsample_168592CF0->methods->SetInt(g_mat_bloom_downsample_168592CF0, g_downsampleMode_168590E80, 0);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomScale_16859ACE0, 1.0f);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomThreshold_16859ABEC, g_BloomThreshold_1422DFE98->fvalue);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomKnee_168590DF8, g_BloomKnee_1422DEED8->fvalue);
    current->methods->DrawRectangle(current, g_mat_bloom_downsample_168592CF0, x4, y4, w4, h4, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomThreshold_16859ABEC, 0.0f);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomKnee_168590DF8, 0.0f);

    // Horizontal downsample to 1/16 width
    {
        auto* target = g_rtQuarterFB0_16859ACA8;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_bloom_downsample_168592CF0->methods->SetInt(g_mat_bloom_downsample_168592CF0, g_downsampleMode_168590E80, 1);
    g_mat_bloom_downsample_168592CF0->methods->SetTexture(g_mat_bloom_downsample_168592CF0, g_basetexture_16859AC28, g_rtSmallFB1_16859AC88);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomScale_16859ACE0, g_BloomDownsampleScale_1422DE438->fvalue);
    current->methods->DrawRectangle(current, g_mat_bloom_downsample_168592CF0, x16, y4, w16, h4, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);

    // Horizontal downsample to 1/32 width
    {
        auto* target = g_rtQuarterFB1_168592D90;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_bloom_downsample_168592CF0->methods->SetInt(g_mat_bloom_downsample_168592CF0, g_downsampleMode_168590E80, 0);
    g_mat_bloom_downsample_168592CF0->methods->SetTexture(g_mat_bloom_downsample_168592CF0, g_basetexture_16859AC28, g_rtQuarterFB0_16859ACA8);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomScale_16859ACE0, g_BloomDownsampleScale_1422DE438->fvalue);
    current->methods->DrawRectangle(current, g_mat_bloom_downsample_168592CF0, w32, y4, w32, h4, false,
        static_cast<float>(x16), static_cast<float>(y4), static_cast<float>(x16 + w16), static_cast<float>(y4 + h4),
        fbW16, fbH4, nullptr, 1, 1, 0.0f);

    // Configure separable blur UV bounds for the 1/32 horizontal chain
    const float minV4 = static_cast<float>(y4) * invFbH4 + invFbH4 * 0.5f;
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_minUVs_16859AC84,
        static_cast<float>(static_cast<float>(w32) * invFbW32 + 0.5 * invFbW32), minV4);
    const float rangeV4 = static_cast<float>(h4) * invFbH4 - invFbH4;
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_uvRangeWidth_168590B38,
        static_cast<float>(w32) * invFbW32 - invFbW32, rangeV4);

    // First horizontal blur pass at 1/32 width
    {
        auto* target = g_rtEighthFB0_168591370;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtQuarterFB1_168592D90);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 0);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 6);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, w32, y4, w32, h4, false,
        static_cast<float>(w32), static_cast<float>(y4), static_cast<float>(w32 + w32), static_cast<float>(y4 + h4),
        fbW32, fbH4, nullptr, 1, 1, 0.0f);

    // Second horizontal blur pass at 1/32 width
    {
        auto* target = g_rtQuarterFB1_168592D90;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtEighthFB0_168591370);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 0);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, w32, y4, w32, h4, false,
        static_cast<float>(w32), static_cast<float>(y4), static_cast<float>(w32 + w32), static_cast<float>(y4 + h4),
        fbW32, fbH4, nullptr, 1, 1, 0.0f);

    // Vertical blur pass at 1/32 width, then reset kernel
    {
        auto* target = g_rtEighthFB0_168591370;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtQuarterFB1_168592D90);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 1);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 5);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, w32, y4, w32, h4, false,
        static_cast<float>(w32), static_cast<float>(y4), static_cast<float>(w32 + w32), static_cast<float>(y4 + h4),
        fbW32, fbH4, nullptr, 1, 1, 0.0f);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 4);

    // Secondary bright-pass extraction with interval/ring threshold override
    {
        auto* target = g_rtSmallFB1_16859AC88;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_bloom_downsample_168592CF0->methods->SetTexture(g_mat_bloom_downsample_168592CF0, g_basetexture_16859AC28, g_rtSmallFB0_168590B48);
    g_mat_bloom_downsample_168592CF0->methods->SetInt(g_mat_bloom_downsample_168592CF0, g_downsampleMode_168590E80, 0);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomScale_16859ACE0, 1.0f);

    float threshold;
    if (bOverrideBloom)
    {
        threshold = g_BloomSecondaryThreshold_1422E2728->fvalue;
    }
    else if (IsPlayerInInterval_140766A60())
    {
        threshold = 0.0f;
    }
    else if (OutsideActiveRing_140765E70())
    {
        threshold = GetRingBloom_140766110();
    }
    else
    {
        threshold = g_BloomSecondaryThreshold_1422E2728->fvalue;
    }
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomThreshold_16859ABEC, threshold);
    current->methods->DrawRectangle(current, g_mat_bloom_downsample_168592CF0, x4, y4, w4, h4, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomThreshold_16859ABEC, 0.0f);

    // Configure separable blur UV bounds for the quarter-resolution chain
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_minUVs_16859AC84,
        static_cast<float>(static_cast<float>(x4) * invFbW4 + 0.5 * invFbW4), minV4);
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_uvRangeWidth_168590B38,
        static_cast<float>(w4) * invFbW4 - invFbW4, rangeV4);

    // Horizontal blur at quarter resolution
    {
        auto* target = g_rtSmallFB0_168590B48;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtSmallFB1_16859AC88);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 0);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 6);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, x4, y4, w4, h4, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);

    // Vertical blur at quarter resolution
    {
        auto* target = g_rtSmallFB1_16859AC88;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtSmallFB0_168590B48);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 1);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, x4, y4, w4, h4, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);

    // Downsample quarter-resolution bloom to 1/16 resolution
    {
        auto* target = g_rtSixteenthFB0_168592DB8;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_bloom_downsample_168592CF0->methods->SetTexture(g_mat_bloom_downsample_168592CF0, g_basetexture_16859AC28, g_rtSmallFB1_16859AC88);
    g_mat_bloom_downsample_168592CF0->methods->SetInt(g_mat_bloom_downsample_168592CF0, g_downsampleMode_168590E80, 3);
    g_mat_bloom_downsample_168592CF0->methods->SetFloat(g_mat_bloom_downsample_168592CF0, g_bloomScale_16859ACE0, g_BloomSixteenthScale_1422DFC98->fvalue);
    current->methods->DrawRectangle(current, g_mat_bloom_downsample_168592CF0, x16, y16, w16, h16, false,
        static_cast<float>(x4), static_cast<float>(y4), static_cast<float>(x4 + w4), static_cast<float>(y4 + h4),
        fbW4, fbH4, nullptr, 1, 1, 0.0f);

    // Configure separable blur UV bounds for the 1/16 chain
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_minUVs_16859AC84,
        static_cast<float>(static_cast<float>(x16) * invFbW16 + 0.5 * invFbW16),
        static_cast<float>(y16) * invFbH16 + invFbH16 * 0.5f);
    g_mat_blurfilter_168592DA8->methods->SetVector2(g_mat_blurfilter_168592DA8, g_uvRangeWidth_168590B38,
        static_cast<float>(w16) * invFbW16 - invFbW16,
        static_cast<float>(h16) * invFbH16 - invFbH16);

    // Horizontal blur at 1/16 resolution
    {
        auto* target = g_rtSixteenthFB1_168591B90;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtSixteenthFB0_168592DB8);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 0);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 7);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, x16, y16, w16, h16, false,
        static_cast<float>(x16), static_cast<float>(y16), static_cast<float>(x16 + w16), static_cast<float>(y16 + h16),
        fbW16, fbH16, nullptr, 1, 1, 0.0f);

    // Vertical blur at 1/16 resolution, then reset kernel
    {
        auto* target = g_rtSixteenthFB0_168592DB8;
        RenderContextRef scope(g_Materials_14D40B378);
        scope.SetTarget(target);
    }
    g_mat_blurfilter_168592DA8->methods->SetTexture(g_mat_blurfilter_168592DA8, g_basetexture_16859ACB4, g_rtSixteenthFB1_168591B90);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurDirection_168592D18, 1);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, x16, y16, w16, h16, false,
        static_cast<float>(x16), static_cast<float>(y16), static_cast<float>(x16 + w16), static_cast<float>(y16 + h16),
        fbW16, fbH16, nullptr, 1, 1, 0.0f);
    g_mat_blurfilter_168592DA8->methods->SetInt(g_mat_blurfilter_168592DA8, g_blurKernel_168592DC8, 4);
}
