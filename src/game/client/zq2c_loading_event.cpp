#include <new>
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Flyout;
struct Registry;
struct Surface;
struct PanelMethods
{
    void* pad00[0x860 / 8];
    void (*Close)(Panel*);
};
struct FlyoutMethods
{
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct RegistryMethods
{
    void* pad00[0x98 / 8];
    void* (*Find)(Registry*, int64);
};
struct SurfaceMethods
{
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const char*);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x41c - 8];
    int kind;
    byte pad420[0x770 - 0x420];
    float opacity;
};
struct Flyout { FlyoutMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct GameUI
{
    byte pad000[0x308];
    int64 handles[5];
    byte pad330[8];
    int current;
    byte pad33c[4];
    int kind4Index;
    int kind5Index;
    byte pad348[0x370 - 0x348];
    int activationState;
    byte pad374[5];
    bool showLoading;
    byte pad37a;
    bool closing;
};

extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
struct KeyValues
{
    byte pad00[3];
    byte nameLow;
    byte pad04[0x2a - 4];
    uint16 nameHigh;
};
struct Symbols;
struct SymbolMethods
{
    void* pad00[4];
    const char* (*String)(Symbols*, uint32);
};
struct Symbols { SymbolMethods* methods; };
extern "C" Symbols g_KeyValues_141F105C0;
extern "C" const char g_EmptyString_141324120[];
extern "C" int CompareNames_140466D30(const char*, const char*);
extern "C" __declspec(noalias) void ActivateUI_14092B9B0(GameUI*);
extern "C" void CloseLoadingWindow_14094AF70(Panel*);
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" Panel* OpenGameUIWindow(GameUI*, const int*, void*, bool);
static DECOMP_NOINLINE Panel* FindUIWindow_14092AA60(GameUI* ui, const int* kind, void* parent, bool active, void*)
{
    return OpenGameUIWindow(ui, kind, parent, active);
}

extern "C" void SetWindowOpacity_14094B340(Panel*, float);

static FORCEINLINE Panel* PanelForHandle(int64 handle)
{
    if (handle == -1)
        return nullptr;
    void* panel = g_VGui_14D40B3C0->methods->Find(g_VGui_14D40B3C0, handle);
    if (!panel)
        return nullptr;
    return g_PanelSurface_14D40B358->methods->ResolvePanel(g_PanelSurface_14D40B358, panel, g_ClientModule_167F4FAF0);
}
}

extern "C" __declspec(dllexport) Panel* DispatchEventWindow(GameUI* ui, const int* kind, void* parent, bool active, void* params)
{
    return FindUIWindow_14092AA60(ui, kind, parent, active, params);
}

// @decomp va=0x14092c300 symbol=GameUI_OnPanelEvent status=cleaned name=BaseModUI::CBaseModPanel::OnPanelEvent subsys=client_entities
extern "C" void GameUI_OnPanelEvent(GameUI* ui, KeyValues* message)
{
    const char* name;
    if (message)
        name = g_KeyValues_141F105C0.methods->String(&g_KeyValues_141F105C0, (uint32(message->nameHigh) << 8) | message->nameLow);
    else
        name = g_EmptyString_141324120;
    if (ui->activationState)
    {
        ui->activationState = 1;
        ActivateUI_14092B9B0(ui);
    }
    else if (!CompareNames_140466D30("OnEngineLevelLoadingSession", name) && ui->showLoading)
    {
        const int64 previousHandle = ui->handles[2];
        float previousOpacity = 0.0f;
        if (Panel* window = PanelForHandle(previousHandle))
        {
            previousOpacity = window->opacity;
            CloseLoadingWindow_14094AF70(window);
            ui->handles[2] = -1;
        }
        Flyout* flyout = g_ActiveFlyout_14D4DCFD8;
        const int empty = 0;
        const bool wasClosing = ui->closing;
        ui->closing = true;
        if (flyout && flyout->methods->IsOpen(flyout))
        {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, nullptr);
        }
        int64* handle = ui->handles;
        for (uint64 remaining = 4; remaining; --remaining, ++handle)
        {
            if (Panel* panel = PanelForHandle(*handle))
            {
                switch (panel->kind)
                {
                case 4:
                    ui->kind4Index = empty;
                    break;
                case 5:
                    ui->kind5Index = empty;
                    break;
                case 1:
                    goto close;
                default:
                close:
                    panel->methods->Close(panel);
                    *handle = -1;
                    break;
                }
            }
        }
        ui->current = empty;
        int kind;
        int* kindPtr = &kind;
        new (&ui->closing) bool(wasClosing);
        *kindPtr = 2;
        if (Panel* window = FindUIWindow_14092AA60(ui, kindPtr, nullptr, true, nullptr))
            SetWindowOpacity_14094B340(window, previousOpacity);
    }
}
