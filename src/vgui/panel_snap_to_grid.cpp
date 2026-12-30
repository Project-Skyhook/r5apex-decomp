#include "vgui/panel_access.h"
#include <intrin.h>

using namespace PanelAccess;

namespace
{
struct Grid { byte pad[16]; int x, y; };
}

// @decomp va=0x14048e610 symbol=Panel_SnapToGrid status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SnapToGrid(Grid* grid, Panel* panel)
{
    int x, y, w, h;
    auto manager = g_Manager_14D40B358;
    auto table = manager->methods;
    table->GetPosition(manager, panel->methods->Handle(panel), &x, &y);
    GetSize(panel, w, h);
    x = x / grid->x * grid->x;
    y = y / grid->y * grid->y;
    manager = g_Manager_14D40B358;
    table = manager->methods;
    int left = x, top = y;
    table->SetPosition(manager, panel->methods->Handle(panel), left, top);
    int bottom = y + h;
    int right = x + w;
    bottom -= bottom % grid->y;
    right -= right % grid->x;
    int height = bottom - y;
    int width = right - x;
    manager = g_Manager_14D40B358;
    table = manager->methods;
    table->SetSize(manager, panel->methods->Handle(panel), width, height);
}
