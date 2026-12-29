// VGUI panel virtual slot query forwarders
#include "tier0/platform.h"

namespace {
struct Panel { virtual void* GetVPanel() = 0; };
struct Service;
using Query = u64 (*)(Service*, void*);
struct Service { const Query* methods; };

template<int Slot>
static FORCEINLINE u64 QueryPanel(Panel* panel, Service* service)
{
    const Query* methods = service->methods;
    void* handle = panel->GetVPanel();
    return methods[Slot](service, handle);
}
}

extern "C" Service* g_PanelService_14D40B3B0;
extern "C" Service* g_PanelService_14D40B358;

// @decomp va=0x1404a5220 symbol=Panel_QuerySlot60_4A5220 status=cleaned name=shared_vfunc_4a5220 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot60_4A5220(Panel* panel)
{
    return QueryPanel<60>(panel, g_PanelService_14D40B3B0);
}

// @decomp va=0x1404c3a40 symbol=Panel_QuerySlot39_4C3A40 status=cleaned name=shared_vfunc_4c3a40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot39_4C3A40(Panel* panel)
{
    return QueryPanel<39>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404c3e60 symbol=Panel_QuerySlot31_4C3E60 status=cleaned name=shared_vfunc_4c3e60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot31_4C3E60(Panel* panel)
{
    return QueryPanel<31>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404c3ea0 symbol=Panel_QuerySlot45_4C3EA0 status=cleaned name=shared_vfunc_4c3ea0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot45_4C3EA0(Panel* panel)
{
    return QueryPanel<45>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404c3ee0 symbol=Panel_QuerySlot46_4C3EE0 status=cleaned name=shared_vfunc_4c3ee0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot46_4C3EE0(Panel* panel)
{
    return QueryPanel<46>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404c4000 symbol=Panel_QuerySlot79_4C4000 status=cleaned name=shared_vfunc_4c4000 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot79_4C4000(Panel* panel)
{
    return QueryPanel<79>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404c4040 symbol=Panel_QuerySlot43_4C4040 status=cleaned name=shared_vfunc_4c4040 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot43_4C4040(Panel* panel)
{
    return QueryPanel<43>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404ce240 symbol=Panel_QuerySlot54_4CE240 status=cleaned name=shared_vfunc_4ce240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot54_4CE240(Panel* panel)
{
    return QueryPanel<54>(panel, g_PanelService_14D40B358);
}

// @decomp va=0x1404ce280 symbol=Panel_QuerySlot55_4CE280 status=cleaned name=shared_vfunc_4ce280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_QuerySlot55_4CE280(Panel* panel)
{
    return QueryPanel<55>(panel, g_PanelService_14D40B358);
}

namespace {
struct ListViewPanel { const void* const* methods; };
}

// @decomp va=0x1404b92e0 symbol=ListViewPanel_DispatchPair status=cleaned name=vgui::ListViewPanel::vfunc_257 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListViewPanel_DispatchPair(ListViewPanel* panel, int value)
{
    using Dispatch = void (*)(ListViewPanel*, int);
    reinterpret_cast<Dispatch>(panel->methods[255])(panel, value);
    reinterpret_cast<Dispatch>(panel->methods[256])(panel, value);
}
