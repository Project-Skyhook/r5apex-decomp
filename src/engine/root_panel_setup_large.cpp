// Source Engine: Configures a root VGUI panel Z-order and visibility state.
#include "tier0/platform.h"

union PanelContext
{
    void *context;
    int height;
};

struct Panel
{
    struct VTable
    {
        void *(*GetVPanel)(Panel *);
        void *pad1[37];
        void (*SetVisible)(Panel *, bool);
        void *pad2[29];
        void (*SetMode)(Panel *, int);
        void *pad3[7];
        void (*SetPaint)(Panel *, bool);
        void (*SetBackground)(Panel *, bool);
        void (*SetBorder)(Panel *, bool);
    } *vtable;
};

struct Surface
{
    struct VTable
    {
        void *pad[57];
        void (*GetScreenSize)(Surface *, int &, int &);
    } *vtable;
};

struct PanelManager
{
    struct VTable
    {
        void *pad[17];
        void (*SetZPos)(PanelManager *, void *, int);
    } *vtable;
};

extern Surface *g_Surface_14D40B378;
extern PanelManager *g_PanelManager_14D40B358;
extern "C" void SetBounds_1404C3930(Panel *, int, int, int, int);

// @decomp va=0x1402822d0 symbol=SetupRootPanel_1402822D0 status=cleaned name=SetupRootPanel subsys=engine_core
extern "C" DECOMP_NOINLINE void SetupRootPanel_1402822D0(PanelContext context, Panel *panel, int z, bool visible)
{
    int width;
    int &height = context.height;
    g_Surface_14D40B378->vtable->GetScreenSize(g_Surface_14D40B378, width, height);
    SetBounds_1404C3930(panel, 0, 0, width, height);
    panel->vtable->SetPaint(panel, false);
    panel->vtable->SetBackground(panel, false);
    panel->vtable->SetBorder(panel, false);
    panel->vtable->SetVisible(panel, true);
    panel->vtable->SetMode(panel, 1);
    panel->vtable->SetVisible(panel, visible);
    auto *manager = g_PanelManager_14D40B358;
    manager->vtable->SetZPos(manager, panel->vtable->GetVPanel(panel), z);
}
