#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Dialog_Initialize.
// ---------------------------------------------------------------------------

namespace {
struct Frame;
struct Geometry;
struct Surface;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
    void* pad08[(0x778 - 8) / 8];
    void (*SetTitle)(Frame*, const wchar_t*, bool, bool, const char*);
    void* pad780;
    void (*GetPreferredSize)(Frame*, int*, int*);
    void* pad790[(0x880 - 0x790) / 8];
    void (*EnableResize)(Frame*, bool);
    void* pad888;
    void (*EnableClose)(Frame*, bool);
    void* pad898;
    void (*EnableMinimize)(Frame*, bool);
    void (*EnableMaximize)(Frame*, bool);
    void (*EnableSystemMenu)(Frame*, bool);
    void (*EnablePin)(Frame*, bool);
    void (*EnableMove)(Frame*, bool);
    void* pad8c8[(0x8f0 - 0x8c8) / 8];
    void (*SetPopup)(Frame*, bool);
    void* pad8f8[(0x9d0 - 0x8f8) / 8];
    const char* (*GetTitleImage)(Frame*);
};
struct GeometryMethods {
    void* pad00[0x58 / 8];
    void (*SetSize)(Geometry*, void*, int, int);
    void (*GetSize)(Geometry*, void*, int*, int*);
};
struct SurfaceMethods {
    void* pad00[0x1a8 / 8];
    void (*GetScreenSize)(Surface*, int*, int*);
    void* pad1b0[(0x380 - 0x1b0) / 8];
    void (*SetPopup)(Surface*, void*, bool);
};
struct Geometry { GeometryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct Frame {
    FrameMethods* methods;
    byte pad008[0x3c0 - 8];
    Frame* child;
    byte pad3c8[3];
    bool ready;
    bool fillsScreen;
    bool pending;
    wchar_t title[1];
};

extern "C" Geometry* g_PanelSurface_14D40B358;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void Panel_MakePopup_1404C9710(Frame*);

static FORCEINLINE void GetSize(Frame* frame, int* width, int* height) {
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->GetSize(geometry, frame->methods->GetVPanel(frame), width, height);
}
}

// @decomp va=0x140927990 symbol=Dialog_Initialize status=cleaned name=Dialog_Initialize subsys=client_entities
extern "C" void Dialog_Initialize(Frame* frame) {
    int childWidth, childHeight;
    Frame* child = frame->child;
    child->methods->GetPreferredSize(child, &childWidth, &childHeight);
    const int height = childHeight;
    const int width = childWidth;
    child = frame->child;
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->SetSize(geometry, child->methods->GetVPanel(child), width, height);

    FrameMethods* frameMethods = frame->methods;
    frameMethods->SetTitle(frame, frame->title, false, false, frameMethods->GetTitleImage(frame));
    Panel_MakePopup_1404C9710(frame);
    Surface* surface = g_Surface_14D40B3B0;
    SurfaceMethods* surfaceMethods = surface->methods;
    surfaceMethods->SetPopup(surface, frame->methods->GetVPanel(frame), true);
    frame->methods->SetPopup(frame, true);
    frame->methods->EnableResize(frame, false);
    frame->methods->EnableMove(frame, false);
    frame->methods->EnableMaximize(frame, false);
    frame->methods->EnableSystemMenu(frame, false);
    frame->methods->EnableMinimize(frame, false);
    frame->methods->EnablePin(frame, false);
    frame->methods->EnableClose(frame, false);

    int screenWidth, screenHeight;
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, &screenWidth, &screenHeight);
    int panelWidth, panelHeight;
    GetSize(frame, &panelWidth, &panelHeight);
    if (panelWidth == screenWidth) {
        int checkWidth, checkHeight;
        GetSize(frame, &checkWidth, &checkHeight);
        if (checkHeight == screenHeight) {
            frame->fillsScreen = true;
        }
    }
    const bool pending = frame->pending;
    frame->ready = true;
    if (pending) {
        frame->pending = false;
    }
}
