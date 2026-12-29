#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Panel;
struct PanelSurface;
struct PanelMethods { void* (*GetVPanel)(Panel*); };
struct SurfaceMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
    void* pad68[(0x108 - 0x68) / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct Panel {
    PanelMethods* methods;
    byte pad008[0x458 - 8];
    int style;
    byte pad45c[0x660 - 0x45c];
    int titleStyle;
    int mode;
    byte pad668[0x67c - 0x668];
    int titleHeight;
    byte pad680[0x6c8 - 0x680];
    bool childrenPositioned;
};
struct PanelSurface { SurfaceMethods* methods; };

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void BaseFrame_Layout_1404A5900(Panel*);
extern "C" void Panel_SetBounds_1404C3930(Panel*, int, int, int, int);

static FORCEINLINE int ChildCount(Panel* parent) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        return methods->GetChildCount(surface, parent->methods->GetVPanel(parent));
    }
    return 0;
}

static FORCEINLINE void GetPosition(Panel* panel, int* x, int* y) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    SurfaceMethods* methods = surface->methods;
    methods->GetPosition(surface, panel->methods->GetVPanel(panel), x, y);
}

static FORCEINLINE void GetSize(Panel* panel, int* width, int* height) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    SurfaceMethods* methods = surface->methods;
    methods->GetSize(surface, panel->methods->GetVPanel(panel), width, height);
}
}

// @decomp va=0x140928e40 symbol=Dialog_PositionChildren status=matched name=shared_vfunc_928e40 subsys=client_entities
extern "C" void Dialog_PositionChildren(Panel* parent) {
    BaseFrame_Layout_1404A5900(parent);
    if (parent->style && parent->mode && !parent->childrenPositioned) {
        for (int index = 0; index < ChildCount(parent); ++index) {
            PanelSurface* surface = g_PanelSurface_14D40B358;
            SurfaceMethods* methods = surface->methods;
            void* handle = methods->GetChild(surface, parent->methods->GetVPanel(parent), index);
            Panel* child = methods->ResolvePanel(surface, handle, g_ClientModule_167F4FAF0);
            int x, y;
            GetPosition(child, &x, &y);
            int width, height;
            child = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)child)));
            GetSize(child, &width, &height);
            if (parent->style != 3 && parent->titleStyle) {
                y += parent->titleHeight;
            }
            if (!width) {
                int parentWidth, parentHeight;
                GetSize(parent, &parentWidth, &parentHeight);
                width = parentWidth;
            }
            Panel_SetBounds_1404C3930(child, x, y, width, height);
        }
        parent->childrenPositioned = true;
    }
}
