// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct DebugOverlayPanel
{
    struct Methods
    {
        uintptr_t (*GetPanel)(DebugOverlayPanel*);
        void* slots[25];
        unsigned (*GetScheme)(DebugOverlayPanel*);
    }* methods;
    byte reserved[0x270];
    unsigned font;
    u16 mode;
};

struct Interface
{
    struct Methods
    {
        void* slots[0x520 / 8];
        u16 (*GetMode)(Interface*);
    }* methods;
};
extern "C" Interface* g_Interface_14D40B360;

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
extern "C" void Panel_ApplyScheme_1404C98C0(DebugOverlayPanel*, Scheme*);
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x140749610 symbol=DebugOverlayPanel_ApplyScheme_140749610 status=cleaned name=CDebugOverlayPanel::vfunc_94 subsys=client_entities
extern "C" DECOMP_NOINLINE void DebugOverlayPanel_ApplyScheme_140749610(DebugOverlayPanel* panel, Scheme* scheme)
{
    Panel_ApplyScheme_1404C98C0(panel, scheme);
    panel->font = scheme->methods->GetFont(scheme, "DebugOverlay", false);
    panel->mode = g_Interface_14D40B360->methods->GetMode(g_Interface_14D40B360);
    int width, height;
    g_Surface_14D40B3B0->methods->GetScreenSize(g_Surface_14D40B3B0, width, height);
    PanelService* service = g_PanelService_14D40B358;
    const auto methods = service->methods;
    const int h = height;
    const int w = width;
    methods->SetSize(service, panel->methods->GetPanel(panel), w, h);
    service = g_PanelService_14D40B358;
    service->methods->SetPos(service, panel->methods->GetPanel(panel), 0, 0);
}
