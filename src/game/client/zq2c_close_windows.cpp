// @decomp-ltcg
#include <new>
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Flyout;
struct Registry;
struct Surface;
struct VideoSystem;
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
struct VideoMethods
{
    void* pad00[0x48 / 8];
    void (*Destroy)(VideoSystem*, uint16);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x41c - 8];
    int kind;
};
struct Flyout { FlyoutMethods* methods; };
struct Registry { RegistryMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct VideoSystem { VideoMethods* methods; };
struct GameUI
{
    byte pad000[0x2dc];
    uint16 video;
    byte pad2de[0x2fc - 0x2de];
    bool videoUnavailable;
    byte pad2fd[0x308 - 0x2fd];
    int64 handles[5];
    byte pad330[8];
    int current;
    byte pad33c[4];
    int kind4Index;
    int kind5Index;
    byte pad348[16];
    float videoStart;
    int activeCount;
    bool showOnResume;
    byte pad361[0x378 - 0x361];
    bool suppressBackground;
    bool showLoading;
    byte pad37a;
    bool closing;
};

extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" VideoSystem* g_VideoSystem_14D40B2F0;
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

extern "C" __declspec(dllexport) Panel* DispatchOpenGameUIWindow(GameUI* ui, const int* kind, void* parent, bool active, void* params)
{
    return FindUIWindow_14092AA60(ui, kind, parent, active, params);
}

// @decomp va=0x14092bd90 symbol=GameUI_CloseWindows status=cleaned name=GameUI::CloseWindows subsys=client_entities
extern "C" void GameUI_CloseWindows(GameUI* ui, void*, bool showLoading)
{
    const bool wasClosing = ui->closing;
    ui->closing = true;
    const int empty = 0;
    if (Flyout* flyout = g_ActiveFlyout_14D4DCFD8)
    {
        if (flyout->methods->IsOpen(flyout))
        {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, nullptr);
        }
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
    new (&ui->closing) bool(wasClosing);
    const uint16 video = ui->video;
    ui->showOnResume = false;
    if (video != 0xffff)
    {
        VideoSystem* system = g_VideoSystem_14D40B2F0;
        ui->video = 0xffff;
        system->methods->Destroy(system, video);
    }
    ui->videoUnavailable = false;
    ui->videoStart = -1.0f;
    ui->activeCount = empty;
    ui->showLoading = showLoading;
    if (showLoading)
    {
        const int kind = 2;
        if (Panel* window = FindUIWindow_14092AA60(ui, &kind, nullptr, true, nullptr))
        {
            SetWindowOpacity_14094B340(window, 0.0f);
        }
    }
    ui->suppressBackground = true;
}
