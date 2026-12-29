// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::CBaseModFooterPanel::vfunc_110 (FooterPanel_OnClose).
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Flyout;
struct Child;
struct InputContext;
struct Surface;
struct PanelRegistry;
struct PanelMethods {
    void* pad00[0x78 / 8];
    void (*SetEnabled)(Panel*, bool);
    void* pad80[(0x9e8 - 0x80) / 8];
    void (*SetFooterText)(Panel*, const char*);
};
struct ChildMethods {
    void* pad00[0x5d8 / 8];
    void (*Refresh)(Child*);
};
struct FlyoutMethods {
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct InputMethods {
    void* pad00[0x240 / 8];
    void (*SetCapture)(InputContext*, void*);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const void*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(PanelRegistry*, long long);
};
struct Panel {
    PanelMethods* methods;
    unsigned char pad008[0x3b8 - 8];
    Child* child;
    unsigned char pad3c0[0x418 - 0x3c0];
    int mode;
    unsigned char pad41c[0x6e8 - 0x41c];
    void* footerText;
};
struct Flyout {
    FlyoutMethods* methods;
    unsigned char pad008[0x2d8 - 8];
    Panel* owner;
};
struct Child { ChildMethods* methods; };
struct InputContext { InputMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelRegistry { RegistryMethods* methods; };
struct GameUI {
    unsigned char pad000[0x308];
    long long handles[5];
};
}
extern "C" InputContext g_InputContext_1422D0710;
extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" PanelRegistry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" const char* GetFooterText_140929BF0();
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" int GetMode_14092B210(void*);
extern "C" void Panel_OnClose_1404A7610(Panel*, int);

// @decomp va=0x14093fb00 symbol=FooterPanel_OnClose status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_110 subsys=client_entities
extern "C" void FooterPanel_OnClose(Panel* panel, int reason) {
    g_InputContext_1422D0710.methods->SetCapture(&g_InputContext_1422D0710, nullptr);
    if (panel->footerText) {
        const char* text = GetFooterText_140929BF0();
        panel->methods->SetFooterText(panel, text);
    }
    if (Flyout* flyout = g_ActiveFlyout_14D4DCFD8) {
        Panel* owner = flyout->owner;
        if (flyout->methods->IsOpen(flyout)) {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, owner);
        }
    }
    const int mode = panel->mode;
    if (GetMode_14092B210(g_pGameUI_14D4DCFE8) == mode) {
        panel->methods->SetEnabled(panel, false);
        if (Child* child = panel->child) {
            child->methods->Refresh(child);
        }
    }
    Panel_OnClose_1404A7610(panel, reason);
    const int activeMode = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    const long long handle = g_pGameUI_14D4DCFE8->handles[activeMode];
    if (handle != -1) {
        void* rawPanel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
        if (rawPanel) {
            Panel* footer = g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, rawPanel, g_Module_167F4FAF0);
            if (footer) {
                footer->methods->SetEnabled(footer, false);
                if (Child* child = footer->child) {
                    child->methods->Refresh(child);
                }
            }
        }
    }
}
