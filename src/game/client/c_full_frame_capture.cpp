// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
struct Texture;

struct RenderContext
{
    struct Methods
    {
        void* reserved;
        void (*Release)(RenderContext*);
        void* reserved10[(0x1f8 - 0x10) / 8];
        void (*GetViewport)(RenderContext*, int*, int*, int*, int*);
        void* reserved200[(0x490 - 0x200) / 8];
        void (*CopyRenderTargetToTexture)(RenderContext*, Texture*, int, const int*, const int*);
    }* methods;
};

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x378 / 8];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
        void* reserved380[(0x3f0 - 0x380) / 8];
        RenderContext* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};

extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" Texture* g_pRtFullFrame_16447F8F8[];
extern "C" void AssignTex_14032C520(Texture**, Texture*);

struct RenderContextRef
{
    RenderContext* context;
    FORCEINLINE explicit RenderContextRef(MaterialSystem* system)
        : context(system->methods->GetRenderContext(system)) {}
    FORCEINLINE ~RenderContextRef() { context->methods->Release(context); }
};

struct ViewLayer
{
    struct Methods
    {
        void* reserved[5];
        unsigned (*GetFlags)(ViewLayer*);
    }* methods;
};

struct ViewLayerEntry
{
    ViewLayer* layer;
    void* reserved;
};

struct ViewLayers
{
    ViewLayerEntry* layers;
    byte reserved[0x218];
    int count;
};

struct Setting
{
    byte reserved[0x6c];
    int value;
};

struct FrameState
{
    byte reserved[8];
    int frame;
};

extern "C" Setting* g_FullFrameCopyEnabled_1422D9BF8;
extern "C" Setting* g_ForceFullFrameCopy_1422E30E8;
extern "C" FrameState* g_Globals_14171F448;
extern "C" int g_LastFullFrameCopyFrame_14D4752B0;
extern "C" int g_FullFrameCopyGeneration_14D41529C;
extern "C" int g_LastFullFrameCopyGeneration_14D433B3C;

FORCEINLINE Texture* GetFullFrameTexture()
{
    Texture** slot = &g_pRtFullFrame_16447F8F8[0];
    if (!*slot)
    {
        char name[0x100];
        const char* textureName = "_rt_FullFrameFB";
        size_t i = 0;
        char ch;
        do
        {
            ch = textureName[i];
            name[i++] = ch;
        } while (ch);
        auto* system = g_Materials_14D40B378;
        AssignTex_14032C520(slot, system->methods->FindTexture(system, name, true));
    }
    return *slot;
}

FORCEINLINE void CaptureFullFrameIfNeeded(unsigned flags)
{
    RenderContextRef active(g_Materials_14D40B378);
    int x, y, width, height;
    auto* context = active.context;
    context->methods->GetViewport(context, &x, &y, &width, &height);
    const int copyHeight = height;
    const int copyWidth = width;
    const int top = y;
    const int left = x;
    if (g_FullFrameCopyEnabled_1422D9BF8->value &&
        ((static_cast<unsigned char>(flags >> 3) & 1) || g_ForceFullFrameCopy_1422E30E8->value ||
         g_Globals_14171F448->frame != _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_LastFullFrameCopyFrame_14D4752B0)) ||
         g_LastFullFrameCopyGeneration_14D433B3C != g_FullFrameCopyGeneration_14D41529C))
    {
        RenderContextRef draw(g_Materials_14D40B378);
        Texture* texture = GetFullFrameTexture();
        const int source[4] = {left, top, copyWidth, copyHeight};
        context = draw.context;
        context->methods->CopyRenderTargetToTexture(context, texture, 0, source, nullptr);
        g_LastFullFrameCopyGeneration_14D433B3C = g_FullFrameCopyGeneration_14D41529C;
        g_LastFullFrameCopyFrame_14D4752B0 = g_Globals_14171F448->frame;
    }
}
}

// @decomp va=0x14075b550 symbol=CaptureFullFrameForViewLayers_14075B550 status=cleaned name=CaptureFullFrameForViewLayers subsys=client_entities
extern "C" DECOMP_NOINLINE bool CaptureFullFrameForViewLayers_14075B550(ViewLayers* view)
{
    const int count = view->count;
    int index = 0;
    unsigned flags;
    for (; index < count; ++index)
    {
        auto* layer = view->layers[index].layer;
        flags = layer->methods->GetFlags(layer);
        if (flags & 1)
            goto found;
    }
    return false;
found:
    CaptureFullFrameIfNeeded(flags);
    return true;
}

// @decomp va=0x14072c440 symbol=CaptureFullFrame_14072C440 status=cleaned name=CaptureFullFrame subsys=client_entities
extern "C" DECOMP_NOINLINE void CaptureFullFrame_14072C440(bool force)
{
    CaptureFullFrameIfNeeded(static_cast<unsigned>(force) << 3);
}
