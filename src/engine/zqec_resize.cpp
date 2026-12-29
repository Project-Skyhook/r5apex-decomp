// Engine viewport: handles viewport resize updates across surface and materials.
#include <intrin.h>
#include "tier0/platform.h"

struct ViewportContext
{
    struct VTable
    {
        void *pad;
        void (*Release)(ViewportContext *);
        void *pad2[60];
        void (*Viewport)(ViewportContext *, int, int, int, int);
    } *vt;
};

struct WindowConfig
{
    byte pad[20];
    byte flags;
};

struct ViewportMaterials
{
    struct VTable
    {
        void *pad[48];
        WindowConfig *(*GetConfig)(ViewportMaterials *);
        void *pad2[77];
        ViewportContext *(*GetRenderContext)(ViewportMaterials *);
    } *vt;
};

struct ViewportSurface
{
    struct VTable
    {
        void *pad[138];
        void (*OnScreenSizeChanged)(ViewportSurface *, int, int);
    } *vt;
};

struct ViewportClient
{
    struct VTable
    {
        void *pad[78];
        void (*OnScreenSizeChanged)(ViewportClient *, int, int);
    } *vt;
};

struct ViewportState
{
    byte pad[32];
    bool dirty;
};

extern "C" ViewportState *g_pViewportState_14B383388;
extern "C" ViewportMaterials *g_pViewportMaterials_14D40B378;
extern "C" ViewportSurface *g_pViewportSurface_14D40B3B0;
extern "C" ViewportClient *g_pViewportClient_14B37C3C0;
extern "C" void AdjustGameWindow_140299FB0(int, int, bool, bool);

// @decomp va=0x1402803a0 symbol=OnViewportSizeChanged_1402803A0 status=cleaned name=OnViewportSizeChanged subsys=engine_core
extern "C" DECOMP_NOINLINE void OnViewportSizeChanged_1402803A0(int oldWidth, int oldHeight, int width, int height, int windowWidth, int windowHeight)
{
    auto *state = g_pViewportState_14B383388;
    if (oldWidth == width && oldHeight == height)
        return;

    auto *context = reinterpret_cast<ViewportContext*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_pViewportMaterials_14D40B378->vt->GetRenderContext(g_pViewportMaterials_14D40B378)))));
    byte flags = g_pViewportMaterials_14D40B378->vt->GetConfig(g_pViewportMaterials_14D40B378)->flags;
    if (flags & 1)
        AdjustGameWindow_140299FB0(windowWidth, windowHeight, flags & 1, (flags & 2) != 0);
    state->dirty = true;
    context->vt->Viewport(context, 0, 0, width, height);
    g_pViewportSurface_14D40B3B0->vt->OnScreenSizeChanged(g_pViewportSurface_14D40B3B0, oldWidth, oldHeight);
    if (g_pViewportClient_14B37C3C0)
        g_pViewportClient_14B37C3C0->vt->OnScreenSizeChanged(g_pViewportClient_14B37C3C0, oldWidth, oldHeight);
    context->vt->Release(context);
}
