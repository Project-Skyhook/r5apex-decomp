// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct RenderContext;

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[0x3f0 / 8];
        RenderContext* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct ViewLayer
{
    byte reserved[0x220];
    void* renderList;
};
static_assert(sizeof(ViewLayer) == 0x228, "view layer stride");

struct ViewLayers
{
    byte reserved[0x8a0];
    ViewLayer opaque;
    ViewLayer translucent;
};
struct View
{
    byte viewport[0x40];
    byte reservedToDepth[0x150];
    float depthRange;
    byte reservedToScale[0x14];
    int scale;
};
struct Renderer
{
    byte reserved[0x1a9414];
    bool depthOverride;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct ParticleManager
{
    byte reserved[0x6e];
    bool ready;
};
template<typename Method>
__forceinline Method Command(void* object, size_t offset)
{
    return reinterpret_cast<Method>((*reinterpret_cast<void***>(object))[offset / 8]);
}
}
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" MaterialSystem* g_Renderer_14D40B330;
extern "C" ConVar* g_DrawParticles_1422E3BF8;
extern "C" ConVar* g_DrawParticlePass_1422DA138;
extern "C" const float g_DepthEnd_1415BB7F4;
extern "C" const float g_DepthStart_1415BB760;
extern "C" void PrepareView_140759770(View*, RenderContext*, bool);
extern "C" void DrawLayer_1407616D0(View*, ViewLayer*, void*, int);
extern "C" ParticleManager* ParticleMgr_Get_14072C760();
extern "C" void DrawParticlePass_140B1C240(View*, View*, RenderContext*, int);
static DECOMP_NOINLINE void DrawParticles_140B1C240(View*, View* view, RenderContext* context, int pass)
{
    DrawParticlePass_140B1C240(nullptr, view, context, pass);
}
extern "C" __declspec(dllexport) void DrawViewParticlePass(View* view, RenderContext* context, int pass)
{
    DrawParticles_140B1C240(nullptr, view, context, pass);
}
extern "C" void FinishParticles_1403FB040(View*);

// @decomp va=0x14075ca80 symbol=DrawViewLayers_14075CA80 status=cleaned name=DrawViewLayers subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawViewLayers_14075CA80(Renderer* renderer, View* view, ViewLayers* layers, void* drawInfo)
{
    ViewLayer* opaque = &layers->opaque;
    ViewLayer* translucent = &layers->translucent;
    if (!opaque->renderList && !translucent->renderList)
        return;

    MaterialSystem* materials = g_Materials_14D40B378;
    auto* context = materials->methods->GetContext(materials);
    u64 address;
    _addcarry_u64(0, 0, u64(context), &address);
    context = reinterpret_cast<RenderContext*>(address);
    materials = g_Renderer_14D40B330;
    auto* ptr3 = view->viewport + 0x30;
    auto* ptr2 = view->viewport + 0x20;
    auto* ptr0 = view->viewport;
    auto* ptr1 = view->viewport + 0x10;
    Command<void (*)(MaterialSystem*, int, byte*, byte*, byte*, byte*, float, float)>(materials, 0x90)(
        materials, 1, ptr0, ptr2, ptr3, ptr1,
        view->depthRange, static_cast<float>(view->scale));

    if (renderer->depthOverride)
        Command<void (*)(RenderContext*, float, float)>(context, 0xb8)(context, g_DepthStart_1415BB760, g_DepthEnd_1415BB7F4);
    else
        Command<void (*)(RenderContext*, bool, bool, bool)>(context, 0xd0)(context, false, true, true);

    Command<void (*)(RenderContext*, int)>(context, 0x210)(context, 0);
    Command<void (*)(RenderContext*, int)>(context, 0x260)(context, 0);
    Command<void (*)(RenderContext*, int)>(context, 0x228)(context, 0);
    PrepareView_140759770(view, context, false);
    DrawLayer_1407616D0(view, opaque, drawInfo, 0x1011);
    DrawLayer_1407616D0(view, translucent, drawInfo, 0x1012);
    if (g_DrawParticles_1422E3BF8->value && ParticleMgr_Get_14072C760()->ready && g_DrawParticlePass_1422DA138->value)
    {
        DrawParticles_140B1C240(view, view, context, 3);
        FinishParticles_1403FB040(view);
    }

    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 2);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 1);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 5);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 4);
    Command<void (*)(RenderContext*, int)>(context, 0x1c8)(context, 0);
    Command<void (*)(RenderContext*)>(context, 0x230)(context);
    if (renderer->depthOverride)
        Command<void (*)(RenderContext*, float, float)>(context, 0xb8)(context, 0.0f, g_DepthEnd_1415BB7F4);

    materials = g_Renderer_14D40B330;
    Command<void (*)(MaterialSystem*)>(materials, 0x98)(materials);
    Command<void (*)(RenderContext*)>(context, 8)(context);
}

