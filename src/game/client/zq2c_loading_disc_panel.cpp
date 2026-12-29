#include "tier0/platform.h"

namespace
{
struct Control
{
    struct Methods
    {
        uintptr_t (*GetPanel)(Control*);
        void* slots0[71];
        void (*SetInputEnabled)(Control*, bool, bool);
        void* slots1[4];
        void (*SetPaintEnabled)(Control*, bool);
        void* slots2[12];
        void (*SetScheme)(Control*, int);
    }* methods;
};

struct BuildGroup
{
    struct Methods
    {
        void* slots[4];
        void (*LoadSettings)(BuildGroup*, const char*, const char*, void*, void*);
    }* methods;
};

struct LoadingPanel : Control
{
    byte reserved0[0xec];
    int border;
    byte reserved1[0x188];
    BuildGroup* buildGroup;
    byte reserved2[0x48];
    Control* label;
    Control* progress;
    int screenWidth;
    int screenHeight;
};

struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
        void* reserved[58];
        void (*SetTopmost)(Surface*, uintptr_t, bool);
    }* methods;
};

struct PanelService
{
    struct Methods
    {
        void* slots[2];
        void (*SetPos)(PanelService*, uintptr_t, int, int);
        void* reserved0[9];
        void (*GetSize)(PanelService*, uintptr_t, int&, int&);
        void* reserved1[17];
        void (*SetInputEnabled)(PanelService*, uintptr_t, bool);
    }* methods;
};

struct SchemeManager
{
    struct Methods
    {
        void* slots[5];
        int (*GetScheme)(SchemeManager*, const char*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" PanelService* g_PanelService_14D40B358;
extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" Control::Methods g_LoadingPanelMethods_14142A088;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void EditablePanel_Construct_14049E5B0(LoadingPanel*, Control*, const char*);
extern "C" void Panel_SetParent_1404C49B0(Control*, uintptr_t);
extern "C" void Panel_SetAutoDelete_1404CDFD0(Control*, bool);
extern "C" Control* Label_Construct_1404AAA00(void*, Control*, const char*, const char*);
extern "C" Control* ProgressBar_Construct_1404D7C00(void*, Control*, const char*);
extern "C" void Panel_MakePopup_1404C9710(Control*);
extern "C" void EditablePanel_ApplySettings_1404A06A0(Control*);

static FORCEINLINE void* Allocate(size_t size)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator->methods->Alloc(allocator, size);
}

static FORCEINLINE void MakeTopmost(Control* control)
{
    Panel_MakePopup_1404C9710(control);
    Surface* surface = g_Surface_14D40B3B0;
    surface->methods->SetTopmost(surface, control->methods->GetPanel(control), true);
}
}

// @decomp va=0x14074dc60 symbol=LoadingPanel_Construct_14074DC60 status=cleaned name=CLoadingDiscPanel::CLoadingDiscPanel subsys=client_entities
extern "C" DECOMP_NOINLINE LoadingPanel* LoadingPanel_Construct_14074DC60(LoadingPanel* panel, uintptr_t parent)
{
    EditablePanel_Construct_14049E5B0(panel, nullptr, "CLoadingDiscPanel");
    Surface* surface = g_Surface_14D40B3B0;
    panel->methods = &g_LoadingPanelMethods_14142A088;
    int screenWidth, unusedHeight;
    surface->methods->GetScreenSize(surface, screenWidth, unusedHeight);
    surface = g_Surface_14D40B3B0;
    const int width = screenWidth;
    int unusedWidth, screenHeight;
    surface->methods->GetScreenSize(surface, unusedWidth, screenHeight);

    Panel_SetParent_1404C49B0(panel, parent);
    Panel_SetAutoDelete_1404CDFD0(panel, true);
    if (g_SchemeManager_14D40B3A8->methods->GetScheme(g_SchemeManager_14D40B3A8, "ClientScheme"))
        panel->methods->SetScheme(panel, g_SchemeManager_14D40B3A8->methods->GetScheme(g_SchemeManager_14D40B3A8, "ClientScheme"));

    PanelService* service = g_PanelService_14D40B358;
    service->methods->SetInputEnabled(service, panel->methods->GetPanel(panel), false);
    panel->border = 0;

    void* labelStorage = Allocate(0x318);
    Control* label = labelStorage ? Label_Construct_1404AAA00(labelStorage, panel, "LoadingLabel", "") : nullptr;
    MakeTopmost(label);
    panel->label = label;
    label->methods->SetPaintEnabled(label, false);

    void* progressStorage = Allocate(0x2a0);
    Control* progress = progressStorage ? ProgressBar_Construct_1404D7C00(progressStorage, panel, "LoadingProgress") : nullptr;
    MakeTopmost(progress);

    BuildGroup* group = panel->buildGroup;
    panel->progress = progress;
    group->methods->LoadSettings(group, "resource/LoadingDiscPanel.res", nullptr, nullptr, nullptr);
    EditablePanel_ApplySettings_1404A06A0(panel);
    panel->methods->SetInputEnabled(panel, false, false);

    int panelWidth, panelHeight;
    service = g_PanelService_14D40B358;
    service->methods->GetSize(service, panel->methods->GetPanel(panel), panelWidth, panelHeight);

    const int height = screenHeight;
    const int y = (height - panelHeight) / 2;
    const int x = (width - panelWidth) / 2;
    service = static_cast<PanelService* volatile&>(g_PanelService_14D40B358);
    const auto methods = service->methods;
    const uintptr_t handle = panel->methods->GetPanel(panel);
    methods->SetPos(service, handle, x, y);

    panel->screenWidth = width;
    panel->screenHeight = height;
    return panel;
}

