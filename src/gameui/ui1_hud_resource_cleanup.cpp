// Source Engine gameui: ClearHudResources implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct HudResourceArray
{
    BufferCleanup::Buffer memory;
    size_t count;
    byte additionalData[1];
};
extern "C" void ClearResourceData_1409A3D20(void*);
}

// @decomp va=0x1409b0730 symbol=ClearHudResources_1409B0730 status=cleaned name=ClearHudResources subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ClearHudResources_1409B0730(HudResourceArray* array)
{
    ClearResourceData_1409A3D20(array->additionalData);
    array->count = 0;
    BufferCleanup::Purge(array->memory);
}

