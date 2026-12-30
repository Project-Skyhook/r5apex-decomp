// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[3];
        int (*GetWidth)(Texture*);
        int (*GetHeight)(Texture*);
    }* methods;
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
        void* reserved38[(0x1a0 - 0x38) / 8];
        void (*PushMatrix)(RenderContext*, int);
        void* reserved1a8[4];
        void (*PopMatrix)(RenderContext*, int);
        void* reserved1d0[(0x460 - 0x1d0) / 8];
        void (*DrawRectangle)(RenderContext*, Material*, int, int, int, int, bool, float, float, float, float, int, int, void*, int, int, float);
        void* reserved468[(0x4f0 - 0x468) / 8];
        void (*SetExposureTexture)(RenderContext*, Texture*);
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

extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" Texture* g_rtFullFrameFB_168592DB0;
extern "C" Texture* g_rtSmallFB0_168590B48;
extern "C" Texture* g_rtSmallFB1_16859AC88;
extern "C" Material* g_mat_downsample_backbuffer_1685913B8;
extern "C" Material* g_mat_blurfilter_168592DA8;
extern "C" u16 g_minUVs_16859AC84;
extern "C" u16 g_uvRangeWidth_168590B38;
extern "C" u16 g_basetexture_16859ACB4;
extern "C" u16 g_blurDirection_168592D18;
struct RenderContextRef
{
    RenderContext* context;
    FORCEINLINE explicit RenderContextRef(MaterialSystem* system)
        : context(system->methods->GetRenderContext(system)) {}
    FORCEINLINE explicit RenderContextRef(RenderContext* ready) : context(ready) {}
    FORCEINLINE ~RenderContextRef() { context->methods->Release(context); }
    FORCEINLINE void SetTarget(Texture* target) const { context->methods->SetRenderTarget(context, target); }
};

}

// @decomp va=0x140756a00 symbol=BlurDownsampledFramebuffer_140756A00 status=cleaned name=BlurDownsampledFramebuffer subsys=client_entities
extern "C" DECOMP_NOINLINE void BlurDownsampledFramebuffer_140756A00(RenderContext* current)
{
    auto* framebuffer = g_rtFullFrameFB_168592DB0;
    const int width = framebuffer->methods->GetWidth(framebuffer);
    const int height = framebuffer->methods->GetHeight(framebuffer);
    const int smallWidth = width / 4;
    const int smallHeight = height / 4;
    current->methods->PushMatrix(current, 1);
    current->methods->PushMatrix(current, 2);

    auto* materials = g_Materials_14D40B378;
    auto* downsample = g_mat_downsample_backbuffer_1685913B8;
    auto* firstTarget = g_rtSmallFB0_168590B48;
    {
        const auto lane = _mm_cvtsi64_si128(reinterpret_cast<s64>(materials->methods));
        auto* methods = reinterpret_cast<MaterialSystem::Methods*>(_mm_cvtsi128_si64(lane));
        RenderContextRef scope(methods->GetRenderContext(materials));
        scope.SetTarget(firstTarget);
    }
    current->methods->DrawRectangle(current, downsample, 0, 0, smallWidth, smallHeight, false,
        0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), width, height, nullptr, 1, 1, 0.0f);

    auto* blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetVector2(blur, g_minUVs_16859AC84,
        1.0f / static_cast<float>(smallWidth * 2), 1.0f / static_cast<float>(smallHeight * 2));
    const float fw = static_cast<float>(smallWidth);
    const float fh = static_cast<float>(smallHeight);
    blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetVector2(blur, g_uvRangeWidth_168590B38,
        static_cast<float>(1.0 - 1.0f / fw), 1.0f - 1.0f / fh);

    materials = g_Materials_14D40B378;
    auto* secondTarget = g_rtSmallFB1_16859AC88;
    {
        RenderContextRef scope(materials);
        scope.SetTarget(secondTarget);
    }
    blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetTexture(blur, g_basetexture_16859ACB4, g_rtSmallFB0_168590B48);
    blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetInt(blur, g_blurDirection_168592D18, 0);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, 0, 0, smallWidth, smallHeight, false,
        0.0f, 0.0f, fw, fh, smallWidth, smallHeight, nullptr, 1, 1, 0.0f);

    materials = g_Materials_14D40B378;
    firstTarget = g_rtSmallFB0_168590B48;
    {
        RenderContextRef scope(materials);
        scope.SetTarget(firstTarget);
    }
    blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetTexture(blur, g_basetexture_16859ACB4, g_rtSmallFB1_16859AC88);
    blur = g_mat_blurfilter_168592DA8;
    blur->methods->SetInt(blur, g_blurDirection_168592D18, 1);
    current->methods->DrawRectangle(current, g_mat_blurfilter_168592DA8, 0, 0, smallWidth, smallHeight, false,
        0.0f, 0.0f, fw, fh, smallWidth, smallHeight, nullptr, 1, 1, 0.0f);

    current->methods->PopMatrix(current, 1);
    current->methods->PopMatrix(current, 2);
}

namespace
{
struct ScreenRectangle
{
    int x;
    int y;
    int width;
    int height;
};
struct Setting
{
    byte reserved[0x68];
    float fvalue;
    int ivalue;
};

extern "C" Material* g_mat_exposure_logluminance_168592DD8;
extern "C" Material* g_mat_exposure_downsample4x4_168590E88;
extern "C" Material* g_mat_exposure_adaptation_168590E78;
extern "C" Texture* g_rtTemp128_168591368;
extern "C" Texture* g_rtTemp16_168592DC0;
extern "C" Texture* g_rtTemp2_16859AC18;
extern "C" Texture* g_rtExposure0_1685913B0;
extern "C" Texture* g_rtExposure1_168592D48;
extern "C" u16 g_spotMeteringScreenRatio_16859AC2C;
extern "C" u16 g_basetexture_168590DFC;
extern "C" u16 g_exposureMin_168590E84;
extern "C" u16 g_exposureMax_16859AC80;
extern "C" u16 g_exposureCompensation_16859138C;
extern "C" u16 g_adaptationRate_168592D1C;
extern "C" u16 g_snapExposure_168592D2C;
extern "C" float g_MinExposureMultiplier_14171FB2C;
extern "C" float g_MaxExposureMultiplier_141720634;
extern "C" float g_ExposureCompensationBias_14D415298;
extern "C" float g_ExposureCompensation_14D474E0C;
extern "C" Setting* g_ExposureMin_1422DEB58;
extern "C" Setting* g_ExposureMinScale_1422E2BA8;
extern "C" Setting* g_ExposureMax_1422DDDE8;
extern "C" Setting* g_ExposureMaxScale_1422E1368;
extern "C" Setting* g_FullExposureRange_1422E3A18;
extern "C" Setting* g_ExposureAdaptationRate_1422DBCA8;
extern "C" Setting* g_ExposureCompensation_1422D9238;
extern "C" bool g_SnapExposure_14171DC2E;
extern "C" int g_ExposureBuffer_1696E2C88;
}

// @decomp va=0x140756450 symbol=UpdateAutomaticExposure_140756450 status=cleaned name=UpdateAutomaticExposure subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAutomaticExposure_140756450(RenderContext* current, const ScreenRectangle* rect)
{
    auto* fb = g_rtFullFrameFB_168592DB0;
    int width = fb->methods->GetWidth(fb);
    fb = g_rtFullFrameFB_168592DB0;
    int height = fb->methods->GetHeight(fb);
    auto* target = g_rtTemp128_168591368;
    int smallWidth = target->methods->GetWidth(target);
    target = g_rtTemp128_168591368;
    int smallHeight = target->methods->GetHeight(target);
    auto* system = g_Materials_14D40B378;
    target = g_rtTemp128_168591368;
    {
        RenderContextRef context(system);
        context.SetTarget(target);
    }
    current->methods->DrawRectangle(current, g_mat_exposure_logluminance_168592DD8, 0, 0, smallWidth, smallHeight, false,
        static_cast<float>(rect->x), static_cast<float>(rect->y), static_cast<float>(rect->x + rect->width), static_cast<float>(rect->y + rect->height),
        width, height, nullptr, 1, 1, 0.0f);

    auto* material = g_mat_exposure_logluminance_168592DD8;
    material->methods->SetFloat(material, g_spotMeteringScreenRatio_16859AC2C, 0.8f);
    auto* source = g_rtTemp128_168591368;
    width = source->methods->GetWidth(source);
    source = g_rtTemp128_168591368;
    height = source->methods->GetHeight(source);
    target = g_rtTemp16_168592DC0;
    smallWidth = target->methods->GetWidth(target);
    target = g_rtTemp16_168592DC0;
    smallHeight = target->methods->GetHeight(target);
    material = g_mat_exposure_downsample4x4_168590E88;
    material->methods->SetTexture(material, g_basetexture_168590DFC, g_rtTemp128_168591368);
    system = g_Materials_14D40B378;
    target = g_rtTemp16_168592DC0;
    {
        RenderContextRef context(system);
        context.SetTarget(target);
    }
    current->methods->DrawRectangle(current, g_mat_exposure_downsample4x4_168590E88, 0, 0, smallWidth, smallHeight, false,
        0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), width, height, nullptr, 1, 1, 0.0f);

    source = g_rtTemp16_168592DC0;
    width = source->methods->GetWidth(source);
    source = g_rtTemp16_168592DC0;
    height = source->methods->GetHeight(source);
    target = g_rtTemp2_16859AC18;
    smallWidth = target->methods->GetWidth(target);
    target = g_rtTemp2_16859AC18;
    smallHeight = target->methods->GetHeight(target);
    material = g_mat_exposure_downsample4x4_168590E88;
    material->methods->SetTexture(material, g_basetexture_168590DFC, g_rtTemp16_168592DC0);
    system = g_Materials_14D40B378;
    target = g_rtTemp2_16859AC18;
    {
        RenderContextRef context(system);
        context.SetTarget(target);
    }
    current->methods->DrawRectangle(current, g_mat_exposure_downsample4x4_168590E88, 0, 0, smallWidth, smallHeight, false,
        0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), width, height, nullptr, 1, 1, 0.0f);

    float minimum = g_MinExposureMultiplier_14171FB2C * g_ExposureMin_1422DEB58->fvalue * g_ExposureMinScale_1422E2BA8->fvalue;
    float maximum = g_MaxExposureMultiplier_141720634 * g_ExposureMax_1422DDDE8->fvalue * g_ExposureMaxScale_1422E1368->fvalue;
    if (g_FullExposureRange_1422E3A18->ivalue)
    {
        minimum = 0.0f;
        maximum = 100.0f;
    }
    const float rate = g_ExposureAdaptationRate_1422DBCA8->fvalue;
    const float compensation = g_ExposureCompensation_14D474E0C + g_ExposureCompensationBias_14D415298 + g_ExposureCompensation_1422D9238->fvalue;
    material = g_mat_exposure_adaptation_168590E78;
    material->methods->SetFloat(material, g_exposureMin_168590E84, minimum);
    maximum = minimum > maximum ? minimum : maximum;
    material = g_mat_exposure_adaptation_168590E78;
    material->methods->SetFloat(material, g_exposureMax_16859AC80, maximum);
    material = g_mat_exposure_adaptation_168590E78;
    material->methods->SetFloat(material, g_exposureCompensation_16859138C, compensation);
    material = g_mat_exposure_adaptation_168590E78;
    material->methods->SetFloat(material, g_adaptationRate_168592D1C, rate);
    material = g_mat_exposure_adaptation_168590E78;
    material->methods->SetInt(material, g_snapExposure_168592D2C, g_SnapExposure_14171DC2E);

    const int buffer = (static_cast<unsigned>(g_ExposureBuffer_1696E2C88) - 1u) & 1u;
    g_ExposureBuffer_1696E2C88 = buffer;
    system = g_Materials_14D40B378;
    auto* exposure = g_rtExposure1_168592D48;
    auto* table = system->methods;
    if (!buffer)
        exposure = g_rtExposure0_1685913B0;
    g_SnapExposure_14171DC2E = false;
    {
        RenderContextRef context(table->GetRenderContext(system));
        context.SetTarget(exposure);
    }
    current->methods->DrawRectangle(current, g_mat_exposure_adaptation_168590E78, 0, 0, 1, 1, false,
        0.0f, 0.0f, 1.0f, 1.0f, 1, 1, nullptr, 1, 1, 0.0f);
    current->methods->SetExposureTexture(current, exposure);
}
