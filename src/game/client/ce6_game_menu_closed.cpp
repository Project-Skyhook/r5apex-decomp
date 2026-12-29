#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: OnGameMenuPanelClosed.
// ---------------------------------------------------------------------------

namespace {
using PanelHandle = int64;
constexpr PanelHandle InvalidPanel = -1;
constexpr int FooterHandleIndex = 4;
struct Footer;
struct MenuPanel;
struct VGui;
struct Surface;
struct UISystem;

struct VGuiMethods {
    void* pad00[0x98 / 8];
    void* (*ResolveHandle)(VGui*, PanelHandle);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    void* (*ResolvePanel)(Surface*, void*, const char*);
};
struct UISystemMethods {
    void* pad00[4];
    bool (*IsActive)(UISystem*);
    void* pad28[2];
    void (*Deactivate)(UISystem*);
};
struct MenuMethods {
    void* pad00[0x130 / 8];
    void (*SetVisible)(MenuPanel*, bool);
    void* pad138[(0x240 - 0x138) / 8];
    void (*Activate)(MenuPanel*, void*, void*);
    void* pad248[(0x850 - 0x248) / 8];
    void (*Focus)(MenuPanel*);
    void* pad858[(0x9a8 - 0x858) / 8];
    void (*Refresh)(MenuPanel*);
};
struct MenuPanel { MenuMethods* methods; };
struct VGui { VGuiMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct UISystem { UISystemMethods* methods; };
struct GameUI {
    byte pad000[0x308];
    PanelHandle handles[5];
    int panelStack[7];
    byte pad34c[0x37b - 0x34c];
    bool closing;
};
struct Footer {
    byte pad000[0x714];
    int mode;
    byte pad718[0x7d8 - 0x718];
    void* primaryText;
    byte pad7e0[0x8b0 - 0x7e0];
    void* secondaryText;
};

extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" UISystem* g_UISystem_14D4EC358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" int g_MenuOpenCount_1647B5698;
extern "C" bool HasVisiblePanels_14092B0E0(GameUI*);
extern "C" void FooterPanel_UpdateLayout_14093E940(Footer*);
extern "C" void PurgePanelList_140786E60();

static FORCEINLINE void ClearMatchingPanel(int& index, int closedPanel) {
    if (index == closedPanel)
        index = 0;
}

template<class T>
static FORCEINLINE T* ResolvePanel(PanelHandle handle) {
    if (handle == InvalidPanel)
        return nullptr;
    void* raw = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
    if (!raw)
        return nullptr;
    return static_cast<T*>(g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, raw, g_ClientModule_167F4FAF0));
}
}

// @decomp va=0x14092b380 symbol=OnGameMenuPanelClosed status=cleaned name=OnGameMenuPanelClosed subsys=client_entities
extern "C" void OnGameMenuPanelClosed(GameUI* ui, int reason, int panel) {
    ui->handles[panel] = InvalidPanel;
    if (!ui->closing && reason > 2) {
        ClearMatchingPanel(ui->panelStack[0], panel);
        ClearMatchingPanel(ui->panelStack[1], panel);
        ClearMatchingPanel(ui->panelStack[2], panel);
        ClearMatchingPanel(ui->panelStack[3], panel);
        ClearMatchingPanel(ui->panelStack[4], panel);
        ClearMatchingPanel(ui->panelStack[5], panel);
        ClearMatchingPanel(ui->panelStack[6], panel);

        int remaining = 7;
        uintp position = reinterpret_cast<uintp>(ui->panelStack + 7);
        while (true) {
            const int available = remaining--;
            position -= sizeof(int);
            if (available <= 0)
                break;
            const int index = *reinterpret_cast<const int*>(position);
            if (!index)
                continue;
            MenuPanel* window = ResolvePanel<MenuPanel>(ui->handles[index]);
            if (!window)
                continue;

            if (Footer* footer = ResolvePanel<Footer>(ui->handles[FooterHandleIndex])) {
                int mode = remaining == 4 ? 1 : remaining == 3 ? 2 : 0;
                if (mode != footer->mode) {
                    footer->mode = mode;
                    FooterPanel_UpdateLayout_14093E940(footer);
                }
            }
            window->methods->Activate(window, nullptr, nullptr);
            window->methods->Refresh(window);
            window->methods->SetVisible(window, true);
            window->methods->Focus(window);
            break;
        }
    }

    if (!HasVisiblePanels_14092B0E0(ui)) {
        if (Footer* footer = ResolvePanel<Footer>(ui->handles[FooterHandleIndex])) {
            footer->primaryText = nullptr;
            FooterPanel_UpdateLayout_14093E940(footer);
            footer->secondaryText = nullptr;
            FooterPanel_UpdateLayout_14093E940(footer);
        }
        PurgePanelList_140786E60();
    }

    if (g_MenuOpenCount_1647B5698 <= 0 && !HasVisiblePanels_14092B0E0(ui) &&
        !g_UISystem_14D4EC358->methods->IsActive(g_UISystem_14D4EC358)) {
        g_UISystem_14D4EC358->methods->Deactivate(g_UISystem_14D4EC358);
    }
}


