// Client rendering: executes screen-space post-processing effects.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct ClientMode
{
    byte data[48];
    float blur;
};
struct ConVar
{
    byte data[0x6c];
    int value;
};
struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* reserved02[61];
        void (*GetViewport)(Context*, int&, int&, int&, int&);
        void* reserved64[17];
        void (*Push)(Context*, int);
        void (*Pop)(Context*);
        void* reserved83[60];
        void (*Begin)(Context*);
        void (*End)(Context*);
        void* reserved145[10];
        void (*BeginEvent)(Context*, int, const char*);
        void (*EndEvent)(Context*);
    }* methods;
};
static_assert(offsetof(Context::Methods, BeginEvent) == 0x4d8, "context layout");
struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};

extern "C" ConVar* g_DisableEffects_1417322D8;
extern "C" ConVar* g_EnableBlur_1422DB448;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" int g_BlurX_14D423B04;
extern "C" int g_BlurY_14D423B08;
extern "C" int g_BlurWidth_14D423B0C;
extern "C" int g_BlurHeight_14D423B10;
extern "C" float g_BlurAmount_14D423B14;
extern "C" float g_Blend_14D40B2A0;
extern "C" void DrawBlur_140756A00(Context*);

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B378->methods->GetContext(g_Materials_14D40B378);
}
}

// @decomp va=0x1405cdf20 symbol=DoPostScreenSpaceEffects_1405CDF20 status=cleaned name=ClientModeShared::DoPostScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void DoPostScreenSpaceEffects_1405CDF20(ClientMode* mode, const void* view)
{
    if (g_DisableEffects_1417322D8->value)
        return;
    struct RenderContext
    {
        Context* ptr;
        ~RenderContext() { ptr->methods->Release(ptr); }
    };
    RenderContext mainContext = {GetContext()};
    Context* context = mainContext.ptr;
    int x, y;
    struct alignas(16) { int width, height; } area;
    context->methods->GetViewport(context, x, y, area.width, area.height);
    const float blurAmount = mode->blur;
    g_BlurX_14D423B04 = x;
    g_BlurY_14D423B08 = y;
    g_BlurWidth_14D423B0C = area.width;
    g_BlurHeight_14D423B10 = area.height;
    g_BlurAmount_14D423B14 = blurAmount;
    context->methods->BeginEvent(context, -1, "DoBlurFade");
    if (!g_EnableBlur_1422DB448->value)
        g_Blend_14D40B2A0 = 0.0f;
    else
    {
        RenderContext blurContext = {GetContext()};
        Context* blur = blurContext.ptr;
        blur->methods->Push(blur, 1);
        blur->methods->Begin(blur);
        DrawBlur_140756A00(blur);
        blur->methods->End(blur);
        blur->methods->Pop(blur);
        g_Blend_14D40B2A0 = 1.0f;
    }
    context->methods->EndEvent(context);
}








