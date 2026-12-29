#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CloseFlyout.
// ---------------------------------------------------------------------------

namespace {
struct Menu;
struct Panel;
struct CloseListener;
struct ParentPanel;
struct PanelSurface;
struct MenuMethods {
    void* (*GetVPanel)(Menu*);
    void* pad08[(0x130 - 8) / 8];
    void (*SetVisible)(Menu*, bool);
};
struct PanelMethods {
    void* pad00[0x5e0 / 8];
    void (*OnMenuClosed)(Panel*);
};
struct ParentMethods {
    void* pad00[0x5d8 / 8];
    void (*Refresh)(ParentPanel*);
};
struct ListenerMethods {
    void* pad00;
    void (*OnMenuClosed)(CloseListener*, ParentPanel*);
};
struct SurfaceMethods {
    void* pad00[0x108 / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct Panel { PanelMethods* methods; };
struct ParentPanel {
    ParentMethods* methods;
    byte pad008[0x484 - 8];
    bool menuOpen;
};
struct CloseListener { ListenerMethods* methods; };
struct PanelSurface { SurfaceMethods* methods; };
struct Menu {
    MenuMethods* methods;
    byte pad008[0x2d8 - 8];
    Panel* anchor;
    byte pad2e0[0x2f0 - 0x2e0];
    CloseListener* listener;
};

extern "C" Menu* g_ActiveFlyout_14D4DCFD8;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_MenuParentType_14288DC98[];
extern "C" ParentPanel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);

static FORCEINLINE int ChildCount(Menu* menu) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        return methods->GetChildCount(surface, menu->methods->GetVPanel(menu));
    }
    return 0;
}
}

// @decomp va=0x14093bd40 symbol=CloseFlyout_14093BD40 status=cleaned name=CloseFlyout subsys=client_entities
extern "C" void CloseFlyout_14093BD40(Menu* menu, ParentPanel* parent) {
    g_ActiveFlyout_14D4DCFD8 = nullptr;
    for (int index = 0; index != ChildCount(menu); ++index) {
        PanelSurface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        void* childHandle = methods->GetChild(surface, menu->methods->GetVPanel(menu), index);
        Panel* child = methods->ResolvePanel(surface, childHandle, g_ClientModule_167F4FAF0);
        child->methods->OnMenuClosed(child);
    }
    if (parent) {
        parent->methods->Refresh(parent);
    }
    menu->methods->SetVisible(menu, false);
    if (CloseListener* listener = menu->listener) {
        listener->methods->OnMenuClosed(listener, parent);
    }
    ParentPanel* anchor = DynamicCast_14119FA5C(menu->anchor, 0, g_PanelType_1428825B0, g_MenuParentType_14288DC98, 0);
    if (anchor && anchor->menuOpen) {
        anchor->menuOpen = false;
    }
}
