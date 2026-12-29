// Client UI: implements HasVisibleWindow, GetPriority, vfunc_128, vfunc_129.
#include "tier0/platform.h"
namespace ClientFooterEvents
{
struct Panel
{
    struct Table
    {
        void* pad[39];
        bool (*IsVisible)(Panel*);
        void* pad2[88];
        void (*Pressed)(Panel*, int);
        void (*Released)(Panel*, int);
    }* methods;
    byte pad[0x714 - 8];
    int mode;
};
struct Registry
{
    struct Table
    {
        void* reserved[19];
        void* (*Find)(Registry*, s64);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* reserved[78];
        Panel* (*GetPanel)(Surface*, void*, const char*);
    }* methods;
};
struct GameUI
{
    byte pad[0x308];
    s64 handles[5];
    int priorities[7];
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int GetMode_14092B210(void*);
static FORCEINLINE Panel* Lookup(s64 handle)
{
    if (handle != -1)
    {
        auto* gui = g_VGui_14D40B3C0;
        void* entry = gui->methods->Find(gui, handle);
        if (entry)
        {
            auto* surface = g_PanelSurface_14D40B358;
            return surface->methods->GetPanel(surface, entry, g_Module_167F4FAF0);
        }
    }
    return nullptr;
}


// @decomp va=0x14092b170 symbol=HasVisibleWindow_14092B170 status=cleaned name=HasVisibleWindow subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasVisibleWindow_14092B170(GameUI* ui)
{
    for (s64 i = 0; i < 4; ++i)
    {
        Panel* panel = Lookup(ui->handles[i]);
        if (i != 2 && panel && panel->methods->IsVisible(panel))
            return true;
    }
    return false;
}

// @decomp va=0x14092b2d0 symbol=GetPriority_14092B2D0 status=cleaned name=GetPriority subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPriority_14092B2D0(GameUI* ui)
{
    const int* priorities = ui->priorities + 7;
    for (int i = 7; i > 0; )
    {
        int index = *--priorities;
        --i;
        if (index)
        {
            Panel* panel = Lookup(ui->handles[index]);
            if (panel && panel->methods->IsVisible(panel))
                return i;
        }
    }
    return 0;
}

// @decomp va=0x14093f9f0 symbol=FooterPressed_14093F9F0 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterPressed_14093F9F0(Panel* self, int key)
{
    if (self->mode == 1)
    {
        int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
        if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
            panel->methods->Pressed(panel, key);
    }
}

// @decomp va=0x14093fa80 symbol=FooterReleased_14093FA80 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterReleased_14093FA80(Panel*, int key)
{
    int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
        panel->methods->Released(panel, key);
}
}

