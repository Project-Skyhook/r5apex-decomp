#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD helpers: panel component lookup accessors.
// ---------------------------------------------------------------------------

namespace {
struct Panel { virtual void* GetVPanel() = 0; };
struct HudElement { u8 pad[0x28]; Panel* panel; };
struct PanelService { const void* const* methods; };
using GetPair = void (*)(PanelService*, void*, int*, int*);
}

extern "C" PanelService* g_PanelService_14D40B358;

// @decomp va=0x14097efd0 symbol=Hud_GetPanelComponent_97EFD0 status=cleaned name=Hud_GetPanelComponent_97EFD0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97EFD0(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[12])(service, handle, &value, &other);
    return value;
}

// @decomp va=0x14097f090 symbol=Hud_GetPanelComponent_97F090 status=cleaned name=Hud_GetPanelComponent_97F090 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97F090(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[12])(service, handle, &other, &value);
    return value;
}

// @decomp va=0x14097f230 symbol=Hud_GetPanelComponent_97F230 status=cleaned name=Hud_GetPanelComponent_97F230 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97F230(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[3])(service, handle, &value, &other);
    return value;
}

// @decomp va=0x14097f2f0 symbol=Hud_GetPanelComponent_97F2F0 status=cleaned name=Hud_GetPanelComponent_97F2F0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97F2F0(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[3])(service, handle, &other, &value);
    return value;
}

// @decomp va=0x14097f490 symbol=Hud_GetPanelComponent_97F490 status=cleaned name=Hud_GetPanelComponent_97F490 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97F490(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[19])(service, handle, &value, &other);
    return value;
}

// @decomp va=0x14097f560 symbol=Hud_GetPanelComponent_97F560 status=cleaned name=Hud_GetPanelComponent_97F560 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Hud_GetPanelComponent_97F560(HudElement* element)
{
    Panel* panel = element->panel;
    PanelService* service = g_PanelService_14D40B358;
    const auto* methods = service->methods;
    void* handle = panel->GetVPanel();
    int value, other;
    reinterpret_cast<GetPair>(methods[19])(service, handle, &other, &value);
    return value;
}
