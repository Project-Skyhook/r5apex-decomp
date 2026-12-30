#include "tier0/platform.h"

namespace
{
struct MessagePanel
{
    struct Methods
    {
        uintptr_t (*GetPanel)(MessagePanel*);
        void* slots[25];
        unsigned (*GetScheme)(MessagePanel*);
    }* methods;
    byte reserved[0x270];
    unsigned font;
};

struct Scheme
{
    struct Methods
    {
        void* slots[3];
        unsigned (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
        void* prefix[34];
        int (*GetFontTall)(Surface*, unsigned);
        void* reserved[110];
        int (*GetTextWidth)(Surface*, unsigned, const wchar_t*);
    }* methods;
};

struct PanelService
{
    struct Methods
    {
        void* prefix[2];
        void (*SetPos)(PanelService*, uintptr_t, int, int);
        void* slots[8];
        void (*SetSize)(PanelService*, uintptr_t, int, int);
    }* methods;
};

extern "C" PanelService* g_PanelService_14D40B358;
extern "C" void Panel_ApplyScheme_1404C98C0(MessagePanel*, Scheme*);
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x14074e2a0 symbol=MessageCharsPanel_ApplyScheme_14074E2A0 status=cleaned name=CMessageCharsPanel::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void MessageCharsPanel_ApplyScheme_14074E2A0(MessagePanel* panel, Scheme* scheme)
{
    Panel_ApplyScheme_1404C98C0(panel, scheme);
    const unsigned font = scheme->methods->GetFont(scheme, "Default", false);
    Surface* surface = g_Surface_14D40B3B0;
    panel->font = font;
    int unusedWidth, height;
    surface->methods->GetScreenSize(surface, unusedWidth, height);
    surface = g_Surface_14D40B3B0;
    const int panelHeight = height;
    int width, unusedHeight;
    surface->methods->GetScreenSize(surface, width, unusedHeight);

    PanelService* service = static_cast<PanelService* volatile&>(g_PanelService_14D40B358);
    const auto serviceMethods = service->methods;
    const auto panelMethods = panel->methods;
    const int panelWidth = static_cast<volatile int&>(width);
    const uintptr_t handle = panelMethods->GetPanel(panel);
    serviceMethods->SetSize(service, handle, panelWidth, panelHeight);
    service = g_PanelService_14D40B358;
    service->methods->SetPos(service, panel->methods->GetPanel(panel), 0, 0);
}
