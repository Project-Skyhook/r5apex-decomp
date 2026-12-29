// VPanelWrapper rectangle and bounds virtual accessors
#include "tier0/platform.h"

namespace PanelRectangles
{
struct Panel;
using Get = void (*)(Panel*, int&, int&, int&, int&);
using Set = void (*)(Panel*, int, int, int, int);
struct Methods
{
    void* reserved[27];
    Get get27, get28;
    Set set29;
    Get getClip;
};
struct Panel { Methods* methods; };
}
using namespace PanelRectangles;

// @decomp va=0x14052c4e0 symbol=VPanelWrapper_get27_14052C4E0 status=cleaned name=VPanelWrapper::vfunc_21 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_get27_14052C4E0(void*, Panel* panel, int& x, int& y, int& w, int& h)
{
    panel->methods->get27(panel, x, y, w, h);
}

// @decomp va=0x14052c520 symbol=VPanelWrapper_get28_14052C520 status=cleaned name=VPanelWrapper::vfunc_22 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_get28_14052C520(void*, Panel* panel, int& x, int& y, int& w, int& h)
{
    panel->methods->get28(panel, x, y, w, h);
}

// @decomp va=0x14052c560 symbol=VPanelWrapper_set29_14052C560 status=cleaned name=VPanelWrapper::vfunc_23 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_set29_14052C560(void*, Panel* panel, int x, int y, int w, int h)
{
    panel->methods->set29(panel, x, y, w, h);
}

// @decomp va=0x14052c5a0 symbol=VPanelWrapper_getClip_14052C5A0 status=cleaned name=VPanelWrapper::GetClipRect subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanelWrapper_getClip_14052C5A0(void*, Panel* panel, int& x, int& y, int& w, int& h)
{
    panel->methods->getClip(panel, x, y, w, h);
}
