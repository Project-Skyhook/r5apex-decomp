#include "tier0/platform.h"

namespace
{
struct ListPanel
{
    struct Methods
    {
        void* (*Handle)(ListPanel*);
        void* slots[293];
        void (*CellAt)(ListPanel*, int, int, int*, int*);
    }* methods;
    byte pad08[0x328];
    int* rows;
    byte pad338[0x10];
    int count;
    byte pad34c[0x68];
    int selected;
    int cursorX;
    int cursorY;
    bool tracking;
};
struct PanelSystem
{
    struct Methods
    {
        void* slots[19];
        void (*GetPos)(PanelSystem*, void*, int*, int*);
    }* methods;
};
extern "C" PanelSystem* g_Panel_14D40B358;
extern "C" void OnCursorMoved_1404C6FD0(ListPanel*, int, int);
}

// @decomp va=0x1404b3e60 symbol=ListPanel_OnCursorMoved status=cleaned name=vgui::ListPanel::OnCursorMoved subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_OnCursorMoved(ListPanel* self, int x, int y)
{
    if (!self->tracking)
        return;
    int sx, sy;
    auto panel = g_Panel_14D40B358;
    auto methods = panel->methods;
    auto handle = self->methods->Handle(self);
    methods->GetPos(panel, handle, &sx, &sy);
    int ax = sx + x;
    int ay = sy + y;
    self->cursorX = ax;
    static_cast<volatile ListPanel*>(self)->cursorY = ay;

    int row, column;
    static_cast<volatile ListPanel*>(self)->methods->CellAt(self, ax, ay, &row, &column);
    int index = row;
    if (index >= 0 && index < self->count)
        index = self->rows[index];
    self->selected = index;
    OnCursorMoved_1404C6FD0(self, x, y);
}
