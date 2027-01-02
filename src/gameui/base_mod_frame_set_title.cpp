#include "tier0/platform.h"

namespace {
struct Frame;
struct Geometry;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
    void* reserved[0x788 / 8 - 1];
    void (*GetPreferredSize)(Frame*, int*, int*);
};
struct GeometryMethods {
    void* reserved[0x58 / 8];
    void (*SetSize)(Geometry*, void*, int, int);
};
struct Geometry { GeometryMethods* methods; };
struct Frame {
    FrameMethods* methods;
    byte pad008[0x3c0 - 8];
    Frame* child;
};
static_assert(offsetof(Frame, child) == 0x3c0, "Title label offset");

extern "C" Geometry* g_PanelSurface_14D40B358;
extern "C" void SetWide_1404AB7F0(Frame*, const wchar_t*, bool);
}

// CBaseModFrame overrides the wide-title setter at virtual slot 0x840.
// @decomp va=0x140927910 symbol=BaseModFrame_SetTitle_140927910 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModFrame_SetTitle_140927910(Frame* frame, const wchar_t* text, bool /*surface*/)
{
    SetWide_1404AB7F0(frame->child, text, false);
    int childWidth, childHeight;
    Frame* child = frame->child;
    child->methods->GetPreferredSize(child, &childWidth, &childHeight);
    const int height = childHeight;
    const int width = childWidth;
    child = frame->child;
    Geometry* geometry = g_PanelSurface_14D40B358;
    GeometryMethods* methods = geometry->methods;
    methods->SetSize(geometry, child->methods->GetVPanel(child), width, height);
}
