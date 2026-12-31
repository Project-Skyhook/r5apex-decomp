#include <intrin.h>
#include "tier0/platform.h"
namespace ClientPanelRestore
{
struct Panel
{
    struct Table
    {
        void* pad[38];
        void (*SetVisible)(Panel*, bool);
        void* pad2[229];
        void (*Close)(Panel*);
        void* pad3[40];
        void (*Activate)(Panel*);
    }* methods;
    byte pad[0x418 - 8];
    int mode, priority;
    byte pad2[8];
    s64 previous;
    bool canRestore;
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
    Panel* result;
    if (handle != -1)
    {
        auto* gui = g_VGui_14D40B3C0;
        void* entry = gui->methods->Find(gui, handle);
        if (entry)
        {
            auto* surface = g_PanelSurface_14D40B358;
            result = surface->methods->GetPanel(surface, entry, g_Module_167F4FAF0);
            return result;
        }
    }
    return nullptr;
}

extern "C" int GetPriority_14092B2D0(GameUI*);

// @decomp va=0x140928500 symbol=RestoreWindow_140928500 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* RestoreWindow_140928500(Panel* self)
{
    return [&self]() -> Panel*
    {
        if (!self->canRestore)
            return nullptr;
        Panel* panel = Lookup(self->previous);
        self->methods->Close(self);
        if (!panel)
        {
            int mode = GetMode_14092B210(g_pGameUI_14D4DCFE8);
            if (mode > 0)
            {
                panel = Lookup(g_pGameUI_14D4DCFE8->handles[mode]);
                _ReadWriteBarrier();
            }
        }

        if (panel && !(self->mode == 1 && GetPriority_14092B2D0(g_pGameUI_14D4DCFE8) >= 3))
        {
            int priority = panel->priority;
            if (GetPriority_14092B2D0(g_pGameUI_14D4DCFE8) <= priority)
                panel->methods->SetVisible(panel, true);
            GameUI* ui = g_pGameUI_14D4DCFE8;
            int slot = panel->priority;
            ui->priorities[slot] = panel->mode;
            priority = panel->priority;
            if (GetPriority_14092B2D0(ui) <= priority)
                panel->methods->Activate(panel);
        }
        return panel;
    }();
}
}
