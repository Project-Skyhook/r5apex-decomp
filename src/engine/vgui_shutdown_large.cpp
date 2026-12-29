// Source Engine: Shuts down CEngineVGui surfaces, panels, and input stack state.
#include "tier0/platform.h"
#include <windows.h>

struct GuiInterface
{
    struct Methods
    {
        void *pad[5];
        void (*Shutdown)(GuiInterface *);
        void *pad2[3];
        void (*Stop)(GuiInterface *);
        void *pad3;
        void (*RunFrame)(GuiInterface *);
    } *vt;
};

struct GuiShutdownPanel
{
    struct Methods
    {
        void *pad[37];
        void (*Destroy)(GuiShutdownPanel *, int);
        void *pad2[10];
        void (*SetParent)(GuiShutdownPanel *, void *);
    } *vt;
};

struct GuiSurface
{
    struct Methods
    {
        void *pad[209];
        void (*SetInputContext)(GuiSurface *, void *);
    } *vt;
};

struct GuiInputStack
{
    struct Methods
    {
        void *pad[9];
        void (*PopInputContext)(GuiInputStack *, void **);
    } *vt;
};

struct GuiShutdownState
{
    byte pad[0x38];
    HMODULE module;
    void *factory;
    GuiShutdownPanel *root, *client, *clientTools, *gameUI, *overlay;
    GuiShutdownPanel *focus, *engineTools, *debug, *steam, *console, *gameDll;
    byte pad2[0x50];
    void *inputInternal;
    void *reserved;
    void *gameContext, *vguiContext;
};

extern bool g_bUsingLegacyAppSystems;
extern GuiInterface *g_pVGui, *g_pGameUI;
extern GuiSurface *g_pMatSystemSurface;
extern GuiInputStack *g_pInputStackSystem;

// @decomp va=0x140282c90 symbol=CEngineVGui_Shutdown_140282C90 status=cleaned name=CEngineVGui::vfunc_16 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_Shutdown_140282C90(GuiShutdownState *gui)
{
    if (g_bUsingLegacyAppSystems)
        gui->client->vt->SetParent(gui->client, nullptr);

    gui->gameUI = nullptr;
    gui->clientTools = nullptr;
    gui->client = nullptr;
    gui->engineTools = nullptr;
    gui->debug = nullptr;
    gui->steam = nullptr;
    gui->focus = nullptr;
    gui->gameDll = nullptr;
    if (gui->root)
        gui->root->vt->Destroy(gui->root, 1);
    GuiInterface *vgui = g_pVGui;
    gui->root = nullptr;

    vgui->vt->RunFrame(vgui);
    g_pGameUI->vt->Shutdown(g_pGameUI);
    g_pGameUI = nullptr;
    g_pVGui->vt->Stop(g_pVGui);

    if (gui->vguiContext)
    {
        g_pMatSystemSurface->vt->SetInputContext(g_pMatSystemSurface, nullptr);
        g_pInputStackSystem->vt->PopInputContext(g_pInputStackSystem, &gui->vguiContext);
    }
    if (gui->gameContext)
        g_pInputStackSystem->vt->PopInputContext(g_pInputStackSystem, &gui->gameContext);

    if (gui->module)
        FreeLibrary(gui->module);
    gui->module = nullptr;
    gui->factory = nullptr;
    gui->inputInternal = nullptr;
}
