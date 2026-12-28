// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_buffer_purge.h"

extern BufferCleanup::Buffer g_buffer_1655B4848;

// @decomp va=0x140950850 symbol=Hud_PurgeBuffer_1655B4848 status=cleaned name=Hud::PurgeBuffer_1655B4848 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_PurgeBuffer_1655B4848()
{
    BufferCleanup::Purge(g_buffer_1655B4848);
}

extern BufferCleanup::Buffer g_buffer_1655B4A78;

// @decomp va=0x140951800 symbol=Hud_PurgeBuffer_1655B4A78 status=cleaned name=Hud::PurgeBuffer_1655B4A78 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_PurgeBuffer_1655B4A78()
{
    BufferCleanup::Purge(g_buffer_1655B4A78);
}
