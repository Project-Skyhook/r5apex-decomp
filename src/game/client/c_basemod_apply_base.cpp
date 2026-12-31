#include <intrin.h>
// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/pointer_bits.h"
#include "vgui/panel_dispatch.h"
#include <intrin.h>

namespace {
struct Frame;
struct Scheme;
struct SchemeManager;
struct Surface;
struct PanelSurface;
struct FrameMethods {
    void* (*GetVPanel)(Frame*);
    void* pad08[(0x138 - 8) / 8];
    bool (*IsVisible)(Frame*);
    void* pad140[(0x1f8 - 0x140) / 8];
    bool (*IsEnabled)(Frame*);
    void* pad200[(0x268 - 0x200) / 8];
    void (*SetProportional)(Frame*, bool);
    void* pad270[(0x2e8 - 0x270) / 8];
    uint32* (*GetSchemeColor)(Frame*, uint32*, const char*, Scheme*);
    void* pad2f0[(0x5d8 - 0x2f0) / 8];
    void (*RequestFocus)(Frame*);
    void (*OnFocusLost)(Frame*);
    void* pad5e8[(0x7f0 - 0x5e8) / 8];
    void (*SetFont)(Frame*, int);
    void* pad7f8[(0x9a0 - 0x7f8) / 8];
    void (*ApplyDialogLayout)(Frame*);
};
struct ProportionalMethods {
    void* pad00[0xd8 / 8];
    bool (*IsProportional)(Frame*);
};
struct SchemeMethods {
    void* pad00;
    const char* (*Read)(Scheme*, const char*);
    void* pad10;
    int (*GetFont)(Scheme*, const char*, bool);
};
struct ManagerMethods {
    void* pad00[0x58 / 8];
    int (*Scale)(SchemeManager*, int);
};
struct SurfaceMethods {
    void* pad00[0x130 / 8];
    int (*FindTexture)(Surface*, const char*);
    void* pad138;
    void (*LoadTexture)(Surface*, int, const char*, int, bool);
    void* pad148[(0x1a0 - 0x148) / 8];
    int (*CreateTexture)(Surface*, bool);
};
struct PanelSurfaceMethods {
    void* pad00[0x108 / 8];
    int (*ChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Frame* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct Frame {
    FrameMethods* methods;
    byte pad008[0x378 - 8];
    uint64 layoutState;
    byte pad380[0x3b8 - 0x380];
    Frame* focusOverride;
    Frame* title;
    byte pad3c8[0x458 - 0x3c8];
    int style;
    int titleFont;
    byte pad460[0x668 - 0x460];
    int titleX;
    int titleY;
    uint32 titleColor;
    uint32 messageTitleColor;
    int tileWidth;
    int tileHeight;
    byte pad680[0x694 - 0x680];
    int pinBottom;
    int pinLeft;
    int footerY;
    int textures[10];
    byte pad6c8[4];
    int buttonFont;
};
struct Scheme { SchemeMethods* methods; };
struct SchemeManager { ManagerMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelSurface { PanelSurfaceMethods* methods; };

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char* const g_DialogTextures_14131AA10[10];
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_MenuParentType_14288DC98[];
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void Frame_ApplyScheme_1404A6860(Frame*, Scheme*);
extern "C" void UpdateDialogLayout_140929960(Frame*);
extern "C" Frame* DynamicCast_14119FA5C(Frame*, int, const void*, const void*, int);

static FORCEINLINE int ReadScaled(SchemeManager* manager, Scheme* scheme, const char* name) {
    ManagerMethods* methods = manager->methods;
    return methods->Scale(PanelDispatch::Receiver(PanelDispatch::Receiver(manager)), ParseInt_1411ADD80(scheme->methods->Read(scheme, name)));
}

static FORCEINLINE int ReadFont(Scheme* scheme, const char* name) {
    SchemeMethods* methods = scheme->methods;
    return methods->GetFont(scheme, methods->Read(scheme, name), true);
}

static FORCEINLINE int ChildCount(Frame* frame, int empty) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        auto* receiver = PanelDispatch::Receiver(surface);
        PanelSurfaceMethods* methods = PanelDispatch::Receiver(surface->methods);
        return methods->ChildCount(receiver, frame->methods->GetVPanel(frame));
    }
    return empty;
}
}

// @decomp va=0x140928a40 symbol=ApplyBase_140928A40 status=cleaned name=BaseModUI::CBaseModFrame::ApplySchemeSettings subsys=client_entities
extern "C" void ApplyBase_140928A40(Frame* frame, Scheme* scheme) {
    Frame_ApplyScheme_1404A6860(frame, scheme);
    const char* titleFontName = scheme->methods->Read(scheme, "FrameTitleBar.Font");
    if (!titleFontName || !*titleFontName)
        titleFontName = "Default";
    FrameMethods* titleMethods = frame->title->methods;
    SchemeMethods* schemeMethods = scheme->methods;
    auto* proportionalMethods = reinterpret_cast<ProportionalMethods*>(frame->methods);
    const bool proportional = proportionalMethods->IsProportional(frame);
    const int titleFont = schemeMethods->GetFont(scheme, titleFontName, proportional);
    titleMethods->SetFont(frame->title, titleFont);

    frame->titleFont = ReadFont(scheme, "Dialog.TitleFont");
    frame->buttonFont = ReadFont(scheme, "Dialog.ButtonFont");
    uint32 color;
    uint32* normalTitleColor = frame->methods->GetSchemeColor(frame, &color, "Dialog.TitleColor", scheme);
    frame->titleColor = *normalTitleColor;
    uint32* messageColor = PanelDispatch::Receiver(frame)->methods->GetSchemeColor(PanelDispatch::Receiver(frame), &color, "Dialog.MessageBoxTitleColor", scheme);
    SchemeManager* manager = g_SchemeManager_14D40B3A8;
    frame->messageTitleColor = *PanelDispatch::Receiver(messageColor);
    const int titleX = ReadScaled(manager, scheme, "Dialog.TitleOffsetX");
    manager = g_SchemeManager_14D40B3A8;
    frame->titleX = titleX;
    const int titleY = ReadScaled(manager, scheme, "Dialog.TitleOffsetY");
    manager = g_SchemeManager_14D40B3A8;
    frame->titleY = titleY;
    const int tileWidth = ReadScaled(manager, scheme, "Dialog.TileWidth");
    manager = g_SchemeManager_14D40B3A8;
    frame->tileWidth = tileWidth;
    const int tileHeight = ReadScaled(manager, scheme, "Dialog.TileHeight");
    manager = g_SchemeManager_14D40B3A8;
    frame->tileHeight = tileHeight;
    const int pinBottom = ReadScaled(manager, scheme, "Dialog.PinFromBottom");
    manager = g_SchemeManager_14D40B3A8;
    frame->pinBottom = pinBottom;
    const int pinLeft = ReadScaled(manager, scheme, "Dialog.PinFromLeft");
    manager = g_SchemeManager_14D40B3A8;
    frame->pinLeft = pinLeft;
    frame->footerY = ReadScaled(manager, scheme, "FooterPanel.OffsetY");

    const char* const* nameEntry = g_DialogTextures_14131AA10;
    int* textureEntry = frame->textures;
    uint64 remaining = 10;
    do {
        Surface* surface = g_Surface_14D40B3B0;
        const char* name = *nameEntry;
        int textureInput = surface->methods->FindTexture(surface, name);
        unsigned textureBits;
        _addcarry_u32(0, static_cast<unsigned>(textureInput), 0, &textureBits);
        int texture = static_cast<int>(textureBits);
        if (texture == -1) {
            surface = g_Surface_14D40B3B0;
            texture = surface->methods->CreateTexture(surface, false);
            surface = g_Surface_14D40B3B0;
            surface->methods->LoadTexture(surface, texture, name, 1, false);
        }
        *textureEntry++ = texture;
        ++nameEntry;
    } while (--remaining);
    frame->methods->ApplyDialogLayout(frame);
    const int empty = 0;
    frame->layoutState = empty;
    if (frame->style) {
        frame->methods->SetProportional(frame, true);
        UpdateDialogLayout_140929960(frame);
        for (int index = empty; index < ChildCount(frame, empty); ++index) {
            PanelSurface* surface = g_PanelSurface_14D40B358;
            PanelSurfaceMethods* methods = PointerOps::ThroughCarry(surface->methods);
            void* handle = methods->GetChild(surface, frame->methods->GetVPanel(frame), index);
            Frame* child = methods->ResolvePanel(PointerOps::ThroughCarry(surface), handle, g_ClientModule_167F4FAF0);
            Frame* button = DynamicCast_14119FA5C(child, 0, g_PanelType_1428825B0, g_MenuParentType_14288DC98, empty);
            if (button && button->methods->IsEnabled(button) && button->methods->IsVisible(button)) {
                if (Frame* previous = frame->focusOverride) {
                    previous->methods->OnFocusLost(previous);
                }
                button->methods->RequestFocus(button);
                break;
            }
        }
    }
}
