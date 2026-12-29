// Source Engine: CEngineVGui::ShowErrorMessage surfaces extended error UI after level load finishes.

#include "tier0/platform.h"
#include <intrin.h>

struct ErrorPanel
{
    struct Methods
    {
        void *pad[38];
        void (*SetVisible)(ErrorPanel *, bool);
        void *pad2[26];
        void (*MoveToFront)(ErrorPanel *);
        void *pad3[11];
        void (*SetMouseInputEnabled)(ErrorPanel *, bool);
        void *pad4[64];
        void (*Activate)(ErrorPanel *, bool);
    } *vt;
};

struct ErrorUI
{
    struct Methods
    {
        void *pad[8];
        void (*OnGameUIHidden)(ErrorUI *);
        void *pad2[2];
        void (*OnLevelLoadingFinished)(ErrorUI *, bool, const char *, const char *);
    } *vt;
};

struct ErrorEngine
{
    struct Methods
    {
        void *pad[210];
        const char *(*GetLevelName)(ErrorEngine *);
        void *pad2[48];
        bool (*IsLevelMainMenuBackground)(ErrorEngine *);
    } *vt;
};

struct ErrorVGui
{
    byte pad[0x50];
    ErrorPanel *client;
    void *tools;
    ErrorPanel *gameUI;
    ErrorPanel *overlay;
    byte pad2[0x34];
    int lastProgressPoint;
    byte pad3[0x40];
    byte flags;
};

extern ErrorUI *g_pGameUI;
extern bool gfExtendedError;
extern char gszDisconnectReason[], gszExtendedDisconnectReason[];
extern ErrorEngine g_ErrorEngine;

// @decomp va=0x140283230 symbol=CEngineVGui_ShowErrorMessage_140283230 status=cleaned name=CEngineVGui::ShowErrorMessage subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_ShowErrorMessage_140283230(ErrorVGui *__restrict gui)
{
    if (!g_pGameUI || !gfExtendedError)
        return;

    g_pGameUI->vt->OnLevelLoadingFinished(g_pGameUI, gfExtendedError,
        gszDisconnectReason, gszExtendedDisconnectReason);
    gui->lastProgressPoint = 0;
    gszDisconnectReason[0] = 0;
    gszExtendedDisconnectReason[0] = 0;
    _ReadWriteBarrier();
    gfExtendedError = false;
    const bool blocked = (gui->flags & 8) != 0;

    if (blocked)
        return;
    const char *level = g_ErrorEngine.vt->GetLevelName(&g_ErrorEngine);
    if (!level || !*level || g_ErrorEngine.vt->IsLevelMainMenuBackground(&g_ErrorEngine))
        return;

    gui->gameUI->vt->SetVisible(gui->gameUI, false);
    gui->overlay->vt->SetVisible(gui->overlay, false);
    gui->gameUI->vt->SetMouseInputEnabled(gui->gameUI, false);
    gui->client->vt->SetVisible(gui->client, true);
    gui->client->vt->MoveToFront(gui->client);
    gui->client->vt->Activate(gui->client, true);
    gui->client->vt->SetVisible(gui->client, true);
    g_pGameUI->vt->OnGameUIHidden(g_pGameUI);
}
