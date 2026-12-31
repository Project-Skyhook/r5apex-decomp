// @decomp-flags /d2SSAOptimizer-
#include "mathlib/vmatrix.h"

namespace
{
struct RenderTarget;

struct ViewState
{
    byte reservedBeforeProjection[0x80];
    VMatrix projection;
    byte reservedBeforeWorld[0x140 - 0xc0];
    VMatrix world;
    byte reservedBeforeViewport[0x20];
    int viewportX;
    int viewportY;
    int viewportWidth;
    int viewportHeight;
    byte reservedBeforePass[0x1d0 - 0x1b0];
    unsigned pass;
};

struct RenderContext
{
    struct Methods
    {
        void* reservedBeforePush[0x38 / 8];
        void (*PushTarget)(RenderContext*, RenderTarget*, RenderTarget*, int*, int);
        void* reservedBeforeSet;
        void (*SetTarget)(RenderContext*, int, RenderTarget*, unsigned, int);
        void* reservedBeforeSize[(0x90 - 0x50) / 8];
        void (*GetTargetSize)(RenderContext*, int&, int&);
        void* reservedBeforeDepth[(0xb8 - 0x98) / 8];
        void (*SetDepthRange)(RenderContext*, float, float);
        void* reservedBeforeClear[(0xd0 - 0xc0) / 8];
        void (*ClearBuffers)(RenderContext*, bool, bool, bool);
        void* reservedBeforeMatrix[(0x1e0 - 0xd8) / 8];
        void (*SetMatrix)(RenderContext*, int, const VMatrix*);
        void* reservedBeforeScale[(0x200 - 0x1e8) / 8];
        void (*SetViewportScale)(RenderContext*, float, float);
    }* methods;
};

struct Materials
{
    struct Methods
    {
        void* reserved[0x378 / 8];
        RenderTarget* (*FindTexture)(Materials*, const char*, bool);
    }* methods;
};

extern "C" Materials* g_Materials_14D40B378;
extern "C" void BuildViewPassMatrices_140753F60(ViewState*, VMatrix*, VMatrix*);

FORCEINLINE void SetAuxiliaryTarget(RenderContext* context, int index, const char* name)
{
    auto* materials = g_Materials_14D40B378;
    auto* methods = context->methods;
    auto* texture = materials->methods->FindTexture(materials, name, true);
    methods->SetTarget(context, index, texture, 0, 0);
}
}

// @decomp va=0x14075ae80 symbol=PrepareViewRenderTargets_14075AE80 status=cleaned name=PrepareViewRenderTargets subsys=client_entities
extern "C" DECOMP_NOINLINE void PrepareViewRenderTargets_14075AE80(
    RenderContext* context, ViewState* view, unsigned clearFlags, RenderTarget* mainTarget)
{
    context->methods->PushTarget(context, mainTarget, nullptr, &view->viewportX, 0);
    if (view->pass <= 1)
    {
        SetAuxiliaryTarget(context, 1, "_rt_MRT1");
        SetAuxiliaryTarget(context, 2, "_rt_MRT2");
        SetAuxiliaryTarget(context, 3, "_rt_MRT3");
        SetAuxiliaryTarget(context, 4, "_rt_MRT4");
    }

    context->methods->SetDepthRange(context, 0.0f, 1.0f);
    if (clearFlags & 0x23)
    {
        context->methods->ClearBuffers(context, clearFlags & 1, (clearFlags >> 1) & 1, (clearFlags >> 5) & 1);
    }

    VMatrix viewMatrix;
    VMatrix combined;
    BuildViewPassMatrices_140753F60(view, &viewMatrix, &combined);
    context->methods->SetMatrix(context, 1, &viewMatrix);
    context->methods->SetMatrix(context, 2, &view->projection);
    context->methods->SetMatrix(context, 4, &combined);
    context->methods->SetMatrix(context, 5, &view->world);

    int targetWidth, targetHeight;
    context->methods->GetTargetSize(context, targetWidth, targetHeight);
    context->methods->SetViewportScale(
        context, static_cast<float>(view->viewportWidth) / targetWidth,
        static_cast<float>(view->viewportHeight) / targetHeight);
}
