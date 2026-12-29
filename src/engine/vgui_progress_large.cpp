// Source Engine: CEngineVGui::UpdateProgressBar refreshes the loading progress bar on the main thread.

#include "tier0/platform.h"
#include <windows.h>

struct ProgressPanel
{
    byte pad[0xa4];
    int lastProgressPoint;
};

struct ProgressTimer
{
    double interval;
};

struct ProgressMaterialSystem
{
    struct VTable
    {
        void *pad[132];
        bool (*IsBusy)(ProgressMaterialSystem *);
    } *vt;
};

struct ProgressSurface
{
    struct VTable
    {
        void *pad[132];
        bool (*IsDrawing)(ProgressSurface *);
        bool (*IsDrawingInWorld)(ProgressSurface *);
    } *vt;
};

struct ProgressUI
{
    struct VTable
    {
        void *pad[23];
        bool (*IsLoading)(ProgressUI *);
    } *vt;
};

extern DWORD g_nMainThreadId;
extern ProgressMaterialSystem *g_pProgressMaterials;
extern ProgressSurface *g_pProgressSurface;
extern ProgressUI *g_pProgressUI;
extern bool g_bUpdatingProgress;
extern int g_nProgressMode, g_nLastProgressTime;
extern void *g_pProgressContext;
extern ProgressTimer g_UpdateTimer, g_PresentTimer;

extern "C" bool CheckTimer_14027AB60(ProgressTimer *);
extern "C" void PumpLoadingEvents_1403433D0();
extern "C" bool IsProgressBlocked_14027EC50(void *);
extern "C" int ProgressTime_140466C70();
extern "C" void PresentProgress_1402835B0();

// @decomp va=0x140283360 symbol=CEngineVGui_UpdateProgressBar_140283360 status=cleaned name=CEngineVGui::UpdateProgressBar subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_UpdateProgressBar_140283360(ProgressPanel *gui, int progress)
{
    if (GetCurrentThreadId() != g_nMainThreadId || g_pProgressMaterials->vt->IsBusy(g_pProgressMaterials)
        || g_bUpdatingProgress)
        return;

    g_bUpdatingProgress = true;
    if (!g_nProgressMode)
    {
        g_UpdateTimer.interval = 0.1f;
        if (CheckTimer_14027AB60(&g_UpdateTimer))
            PumpLoadingEvents_1403433D0();
    }

    if (!g_pProgressSurface->vt->IsDrawing(g_pProgressSurface)
        && !g_pProgressSurface->vt->IsDrawingInWorld(g_pProgressSurface)
        && (!g_pProgressContext || !IsProgressBlocked_14027EC50(g_pProgressContext))
        && g_pProgressUI && g_pProgressUI->vt->IsLoading(g_pProgressUI))
    {
        g_PresentTimer.interval = 0.1f;
        if (CheckTimer_14027AB60(&g_PresentTimer))
        {
            ProgressTime_140466C70();
            g_nLastProgressTime = ProgressTime_140466C70();
            if (g_pProgressUI)
                PresentProgress_1402835B0();
        }
        gui->lastProgressPoint = progress;
    }
    g_bUpdatingProgress = false;
}
