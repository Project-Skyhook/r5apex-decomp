// Source Engine: Allocates and configures the topmost VGui draw-tree debug popup frame.

#include "tier0/platform.h"

struct DrawPanel
{
    struct VTable
    {
        void *(*GetVPanel)(DrawPanel *);
        void *pad[37];
        void (*SetVisible)(DrawPanel *, bool);
        void *pad2[103];
        void (*SetMouseInputEnabled)(DrawPanel *, bool);
        void (*SetKeyBoardInputEnabled)(DrawPanel *, bool);
    } *vtable;
};

struct DrawSurface
{
    struct VTable
    {
        void *pad[64];
        void (*CreatePopup)(DrawSurface *, void *, bool, bool, bool, bool, bool);
        void *pad2[47];
        void (*SetTopmostPopup)(DrawSurface *, void *, bool);
    } *vtable;
};

struct PanelManager
{
    struct VTable
    {
        void *pad[12];
        void (*GetSize)(PanelManager *, void *, int &, int &);
        void *pad2[69];
        void (*Enable)(PanelManager *, void *, bool);
    } *vtable;
};

struct PanelAllocator
{
    struct VTable
    {
        void *pad;
        void *(*Alloc)(PanelAllocator *, size_t);
    } *vtable;
};

extern PanelAllocator *g_Allocator_14D40B538;
extern "C" PanelAllocator *GetAllocator_140462930();
extern "C" DrawPanel *ConstructFrame_140286D00(void *, DrawPanel *);
extern "C" void InitPanel_1404C9710(DrawPanel *);
extern "C" void SetBounds_1404C3930(DrawPanel *, int, int, int, int);

extern DrawSurface *g_Surface_14D40B3B0;
extern DrawPanel *g_DrawTreeFrame_14B3833A0;
extern PanelManager *g_PanelManager_14D40B358;

static FORCEINLINE int GetWidth(DrawPanel *panel)
{
    auto *manager = g_PanelManager_14D40B358;
    int width, height;
    manager->vtable->GetSize(manager, panel->vtable->GetVPanel(panel), width, height);
    return width;
}

static FORCEINLINE int GetHeight(DrawPanel *panel)
{
    auto *manager = g_PanelManager_14D40B358;
    int width, height;
    manager->vtable->GetSize(manager, panel->vtable->GetVPanel(panel), width, height);
    return height;
}

// @decomp va=0x140288d40 symbol=CreateDrawTreeFrame_140288D40 status=cleaned name=CreateDrawTreeFrame_140288D40 subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateDrawTreeFrame_140288D40(DrawPanel *parent)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *memory = g_Allocator_14D40B538->vtable->Alloc(g_Allocator_14D40B538, 0x418);
    DrawPanel *frame = memory ? ConstructFrame_140286D00(memory, parent) : nullptr;
    InitPanel_1404C9710(frame);

    DrawSurface *surface = g_Surface_14D40B3B0;
    surface->vtable->SetTopmostPopup(surface, frame->vtable->GetVPanel(frame), true);
    auto *table = frame->vtable;
    g_DrawTreeFrame_14B3833A0 = frame;
    table->SetVisible(frame, false);
    SetBounds_1404C3930(g_DrawTreeFrame_14B3833A0, GetWidth(parent) - 300, 0, 300, GetHeight(parent) - 10);

    frame = g_DrawTreeFrame_14B3833A0;
    surface = g_Surface_14D40B3B0;
    surface->vtable->CreatePopup(surface, frame->vtable->GetVPanel(frame), false, false, false, true, true);
    frame = g_DrawTreeFrame_14B3833A0;
    PanelManager *manager = g_PanelManager_14D40B358;
    manager->vtable->Enable(manager, frame->vtable->GetVPanel(frame), true);
    g_DrawTreeFrame_14B3833A0->vtable->SetKeyBoardInputEnabled(g_DrawTreeFrame_14B3833A0, true);
    g_DrawTreeFrame_14B3833A0->vtable->SetMouseInputEnabled(g_DrawTreeFrame_14B3833A0, true);
}
