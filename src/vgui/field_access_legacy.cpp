// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140513120 symbol=CSurfaceDragDropTarget_AddRef_513120 status=matched name=CSurfaceDragDropTarget::AddRef subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSurfaceDragDropTarget_AddRef_513120(int* p)
{
    return ++p[2];
}

// @decomp va=0x140513130 symbol=CSurfaceDragDropTarget_Release_513130 status=matched name=CSurfaceDragDropTarget::Release subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSurfaceDragDropTarget_Release_513130(int* p)
{
    return --p[2];
}
