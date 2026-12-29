// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CLoadingDisc::UpdateProgressBar.
// ---------------------------------------------------------------------------

namespace
{
struct ProgressBar
{
    struct Methods
    {
        void* slots[239];
        void (*SetProgress)(ProgressBar*, float);
    }* methods;
    byte reserved0[0x27c];
    float progress;
    byte reserved1[8];
    int mode;
};

struct LoadingPanel
{
    struct Methods
    {
        void* slots[39];
        bool (*IsVisible)(LoadingPanel*);
    }* methods;
    byte reserved[0x2d0];
    ProgressBar* progressBar;
};

struct LoadingDisc
{
    void* methods;
    LoadingPanel* panel;
};
}

// @decomp va=0x14074e1a0 symbol=LoadingDisc_UpdateProgressBar_14074E1A0 status=cleaned name=CLoadingDisc::UpdateProgressBar subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadingDisc_UpdateProgressBar_14074E1A0(LoadingDisc* disc, float progress)
{
    LoadingPanel* panel = disc->panel;
    if (panel && panel->methods->IsVisible(panel))
    {
        panel = disc->panel;
        panel->progressBar->mode = 2;
        ProgressBar* bar = panel->progressBar;
        const float previous = bar->progress;
        bar->methods->SetProgress(bar, progress);
        if (panel->progressBar->progress != previous)
            return true;
    }
    return false;
}

