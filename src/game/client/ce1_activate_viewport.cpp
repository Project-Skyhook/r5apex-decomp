#include "tier0/platform.h"

namespace
{
struct ViewportHeader
{
    byte reserved[0x2d0];
};

struct ViewportInterface
{
    byte reserved[0x7a];
    bool active;
};

struct Viewport : ViewportHeader, ViewportInterface {};

extern "C" ViewportInterface* g_ActiveViewport_1693EF490;
extern "C" ViewportInterface* g_LastViewport_1693EF480;
}

// @decomp va=0x1405ce1d0 symbol=ActivateViewport_1405CE1D0 status=matched name=FullscreenViewport::vfunc_277 subsys=client_entities
extern "C" DECOMP_NOINLINE void ActivateViewport_1405CE1D0(Viewport* viewport)
{
    g_ActiveViewport_1693EF490 = static_cast<ViewportInterface*>(viewport);
    viewport->active = true;
    g_LastViewport_1693EF480 = &static_cast<ViewportInterface&>(*viewport);
}

