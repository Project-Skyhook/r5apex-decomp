// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Surface
{
    byte reserved[0x4c];
    bool resizing;
    byte pad[0xc0 - 0x4d];
    void* panel;
    byte state[0x124 - 0xc8];
    int cursor;
    byte settings[0x10140 - 0x128];
    byte flags;
    byte screen[0x10280 - 0x10141];
    bool overrideSize;
    int width, height;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[57];
        void (*GetBackBufferDimensions)(MaterialSystem*, int&, int&);
    }* methods;
};
struct PanelSystem
{
    struct Methods
    {
        void* pad[11];
        void (*SetSize)(PanelSystem*, void*, int, int);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* pad[23];
        void (*PostMessage)(VGui*, void*, void*, void*, float);
        void* unused;
        void (*RunFrame)(VGui*);
    }* methods;
};
struct Scheme
{
    struct Methods
    {
        void* pad[2];
        void (*Reload)(Scheme*);
    }* methods;
};
struct KeyValuesSystem
{
    struct Methods
    {
        void* unused;
        void* (*Alloc)(KeyValuesSystem*, int);
    }* methods;
};
struct UI
{
    struct Methods
    {
        void* pad[112];
        void (*Invalidate)(UI*, void*, bool);
    }* methods;
};
extern "C" int g_ResizeDepth_16705B988;
extern "C" MaterialSystem* g_MaterialSystem_14D40B320;
extern "C" PanelSystem* g_Panel_14D40B358;
extern "C" KeyValuesSystem g_Allocator_141F105C0;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Scheme* g_Scheme_14D40B3A8;
extern "C" UI* g_UI_14D40B3B0;
extern "C" byte g_Fonts_1641E62C0[];
extern "C" void* InitKeyValueInt_140473140(void*, const char*, const char*, int, const char*, int);
extern "C" void ClearFonts_140535F60();
extern "C" void Obj_532a30_Clear_vm(void*);
}

// @decomp va=0x140545a20 symbol=ScreenSizeChanged_140545A20 status=cleaned name=CMatSystemSurface::OnScreenSizeChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScreenSizeChanged_140545A20(Surface* surface, int oldWidth, int oldHeight)
{
    ++g_ResizeDepth_16705B988;
    surface->resizing = true;
    int width, height;
    int w, h;
    if (surface->overrideSize)
    {
        w = width = surface->width;
        h = height = surface->height;
    }
    else
    {
        g_MaterialSystem_14D40B320->methods->GetBackBufferDimensions(g_MaterialSystem_14D40B320, width, height);
        h = height;
        _ReadBarrier();
        w = width;
    }

    byte saved = surface->flags;

    PanelSystem* panels = g_Panel_14D40B358;
    surface->flags = saved & 0x7f;
    panels->methods->SetSize(panels, surface->panel, w, h);
    void* panel = surface->panel;
    void* storage = g_Allocator_141F105C0.methods->Alloc(&g_Allocator_141F105C0, 0x50);
    void* message = storage ? InitKeyValueInt_140473140(storage, "OnScreenSizeChanged", "oldwide", oldWidth, "oldtall", oldHeight) : nullptr;
    g_VGui_14D40B3C0->methods->PostMessage(g_VGui_14D40B3C0, panel, message, nullptr, 0.0f);
    if (width != oldWidth || height != oldHeight)
    {
        ClearFonts_140535F60();
        surface->cursor = -1;
        Obj_532a30_Clear_vm(g_Fonts_1641E62C0);
        g_Scheme_14D40B3A8->methods->Reload(g_Scheme_14D40B3A8);
    }
    g_VGui_14D40B3C0->methods->RunFrame(g_VGui_14D40B3C0);
    g_UI_14D40B3B0->methods->Invalidate(g_UI_14D40B3B0, panel, true);
    surface->resizing = false;
    surface->flags = ((surface->flags ^ saved) & 0x7f) ^ saved;

    --g_ResizeDepth_16705B988;
}
