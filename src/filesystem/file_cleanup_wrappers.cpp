// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_buffer_purge.h"

extern BufferCleanup::Buffer g_buffer_1635A3BA0;

// @decomp va=0x14038db20 symbol=File_PurgeBuffer_1635A3BA0 status=cleaned name=File::PurgeBuffer_1635A3BA0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_PurgeBuffer_1635A3BA0()
{
    BufferCleanup::Purge(g_buffer_1635A3BA0);
}
