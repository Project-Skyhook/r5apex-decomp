#include "tier0/memalloc.h"

namespace
{
struct GameUI { byte pad000[0x10]; byte flags; };
struct ConVar { byte pad000[0x6c]; int value; };
struct ConVarReference
{
    const void* source;
    ConVar* value;
};
struct BaseModPanel;
struct Surface;
struct PanelMethods
{
    void* (*GetVPanel)(BaseModPanel*);
    void* pad008[(0x130 - 8) / 8];
    void (*SetVisible)(BaseModPanel*, bool);
    void* pad138[(0x180 - 0x138) / 8];
    void (*SetParent)(BaseModPanel*, void*);
    void* pad188[(0x260 - 0x188) / 8];
    void (*SetBackgroundPaint)(BaseModPanel*, bool);
    void (*SetBorderPaint)(BaseModPanel*, bool);
    void (*SetForegroundPaint)(BaseModPanel*, bool);
    void* pad278[(0x470 - 0x278) / 8];
    void (*SetMouseInput)(BaseModPanel*, bool);
    void (*SetKeyboardInput)(BaseModPanel*, bool);
};
struct SurfaceMethods
{
    void* pad00[2];
    void (*SetPosition)(Surface*, void*, int, int);
    void* pad018[(0x58 - 0x18) / 8];
    void (*SetSize)(Surface*, void*, int, int);
};
struct ParentProvider;
struct ProviderMethods
{
    void* pad00;
    void* (*GetRootPanel)(ParentProvider*, int);
};
struct ParentProvider { ProviderMethods* methods; };
struct BaseModPanel { PanelMethods* methods; byte pad008[0x3e0 - 8]; };
struct Surface { SurfaceMethods* methods; };
struct LoadingDetente { byte buffer[0x408]; };

extern "C" const void* g_KeyValuesInterface_14D40B300;
extern "C" const byte g_DefaultKeyValuesInterface_141F0EC60[];
extern "C" int g_KeyValuesReferences_14D40B2D4;
extern "C" const byte g_GameUIProvider_160735450[];
extern "C" const void* g_ActiveGameUIProvider_14C119A68;
extern "C" const byte g_MissingConVar_1423323C0[];
extern "C" int g_CurrentUser_14D4DCF8C;
extern "C" const byte g_GameUIInput_1641EE770[];
extern "C" const byte g_GameUIEvents_1635A6540[];
extern "C" const byte g_GameUIContext_141F03730[];
extern "C" const void* g_ActiveGameUIInput_14D410940;
extern "C" const void* g_ActiveGameUIEvents_14D410948;
extern "C" const void* g_ActiveGameUIContext_14D410950;
extern "C" const void* g_GameUIInputReceiver_14D4DCF98;
extern "C" ParentProvider g_ParentProvider_141741310;
extern "C" ParentProvider* g_CurrentParentProvider_14D4DCFA0;
extern "C" const byte g_UIService_1417332A8[];
extern "C" const void* g_CurrentUIService_14D415018;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" int g_LoadingDetenteIndex_14D4DCFB8;
extern "C" LoadingDetente g_LoadingDetentes_1693BE1B0[2];
extern "C" LoadingDetente* g_UIFrontWorkspace_14D4DCFC0;
extern "C" LoadingDetente* g_UIBackWorkspace_14D4DCFD0;
extern "C" void ConVar_Register_14046F2A0(int, void*);
extern "C" void FindConVar_140925080(ConVarReference*, const char*);
extern "C" bool VGui_InitInterfacesList(const char*);
extern "C" BaseModPanel* CreateBaseModPanel_14092A3A0(BaseModPanel*);
extern "C" void LoadingProgress_ClearDetente();
}

// @decomp va=0x140923ac0 symbol=GameUI_Initialize status=cleaned name=CGameUI::Initialize subsys=client_entities
extern "C" DECOMP_NOINLINE void GameUI_Initialize(GameUI* ui)
{
    const void* keyValues = g_KeyValuesInterface_14D40B300;
    if (!keyValues)
        keyValues = g_DefaultKeyValuesInterface_141F0EC60;
    ++g_KeyValuesReferences_14D40B2D4;
    g_KeyValuesInterface_14D40B300 = keyValues;
    ConVar_Register_14046F2A0(8, nullptr);
    g_ActiveGameUIProvider_14C119A68 = g_GameUIProvider_160735450;

    {
        // This client initializes one local user slot.
        ConVarReference controllerUi[1];
        FindConVar_140925080(controllerUi, "gameui_xbox");
        const byte useController = controllerUi[0].source != g_MissingConVar_1423323C0
            && controllerUi[g_CurrentUser_14D4DCF8C].value->value != 0 ? 4 : 0;
        ui->flags &= ~4;
        ui->flags |= useController;
    }
    VGui_InitInterfacesList("GameUI");
    if (VGui_InitInterfacesList("GameUI")) {
        g_ActiveGameUIInput_14D410940 = g_GameUIInput_1641EE770;
        g_ActiveGameUIEvents_14D410948 = g_GameUIEvents_1635A6540;
        g_ActiveGameUIContext_14D410950 = g_GameUIContext_141F03730;
    }
    g_GameUIInputReceiver_14D4DCF98 = g_GameUIInput_1641EE770;
    g_CurrentParentProvider_14D4DCFA0 = &g_ParentProvider_141741310;
    g_CurrentUIService_14D415018 = g_UIService_1417332A8;
    BaseModPanel* allocated = static_cast<BaseModPanel*>(MemAlloc_Get()->AllocImpl(sizeof(BaseModPanel)));
    BaseModPanel* panel = allocated ? CreateBaseModPanel_14092A3A0(allocated) : nullptr;
    {
        Surface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->SetPosition(surface, panel->methods->GetVPanel(panel), 0, 0);
    }
    {
        Surface* surface = g_PanelSurface_14D40B358;
        SurfaceMethods* methods = surface->methods;
        methods->SetSize(surface, panel->methods->GetVPanel(panel), 1920, 1080);
    }
    panel->methods->SetBackgroundPaint(panel, false);
    panel->methods->SetBorderPaint(panel, true);
    panel->methods->SetForegroundPaint(panel, true);
    panel->methods->SetVisible(panel, true);
    panel->methods->SetMouseInput(panel, true);
    panel->methods->SetKeyboardInput(panel, true);
    ParentProvider* provider = g_CurrentParentProvider_14D4DCFA0;
    void* root = provider->methods->GetRootPanel(provider, 1);
    panel->methods->SetParent(panel, root);

    const unsigned back = g_LoadingDetenteIndex_14D4DCFB8 == 0;
    const uint64 front = !back;
    LoadingDetente* workspace = &g_LoadingDetentes_1693BE1B0[front];
    g_UIBackWorkspace_14D4DCFD0 = workspace;
    LoadingProgress_ClearDetente();
    LoadingDetente* backWorkspace = &g_LoadingDetentes_1693BE1B0[back];
    g_LoadingDetenteIndex_14D4DCFB8 = static_cast<int>(front);
    g_UIFrontWorkspace_14D4DCFC0 = workspace;
    g_UIBackWorkspace_14D4DCFD0 = backWorkspace;
    LoadingProgress_ClearDetente();
}
