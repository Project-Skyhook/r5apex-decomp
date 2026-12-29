#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CLoadingDisc::SetLoadingVisible, CLoadingDisc::SetPausedVisible.
// ---------------------------------------------------------------------------

namespace
{
struct LoadingPanel
{
    struct Methods
    {
        uintptr_t (*GetPanel)(LoadingPanel*);
        void* prefix[37];
        void (*SetVisible)(LoadingPanel*, bool);
        void* slots[225];
        void (*SetText)(LoadingPanel*, const char*);
    }* methods;
};

struct LoadingDisc
{
    void* methods;
    LoadingPanel* loading;
    LoadingPanel* paused;
    uintptr_t parent;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[112];
        void (*SetTopmost)(Surface*, uintptr_t, bool);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" LoadingPanel* LoadingPanel_Construct_14074DC60(void*, uintptr_t);
extern "C" void Panel_MakePopup_1404C9710(LoadingPanel*);

static FORCEINLINE LoadingPanel* CreatePanel(LoadingDisc* disc)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    void* storage = allocator->methods->Alloc(allocator, 0x2e8);
    LoadingPanel* panel = storage ? LoadingPanel_Construct_14074DC60(storage, disc->parent) : nullptr;
    Panel_MakePopup_1404C9710(panel);
    Surface* surface = g_Surface_14D40B3B0;
    surface->methods->SetTopmost(surface, panel->methods->GetPanel(panel), true);
    return panel;
}
}

// @decomp va=0x14074dfd0 symbol=LoadingDisc_SetLoadingVisible_14074DFD0 status=cleaned name=CLoadingDisc::SetLoadingVisible subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDisc_SetLoadingVisible_14074DFD0(LoadingDisc* disc, bool visible)
{
    if (visible && !disc->loading)
        disc->loading = CreatePanel(disc);

    LoadingPanel* panel = disc->loading;
    if (panel)
        panel->methods->SetVisible(panel, visible);
}

// @decomp va=0x14074e0b0 symbol=LoadingDisc_SetPausedVisible_14074E0B0 status=cleaned name=CLoadingDisc::SetPausedVisible subsys=client_entities
extern "C" DECOMP_NOINLINE void LoadingDisc_SetPausedVisible_14074E0B0(LoadingDisc* disc, bool visible)
{
    if (visible && !disc->paused)
    {
        LoadingPanel* panel = CreatePanel(disc);
        disc->paused = panel;
        panel->methods->SetText(panel, "#gameui_paused");
    }

    LoadingPanel* panel = disc->paused;
    if (panel)
        panel->methods->SetVisible(panel, visible);
}

