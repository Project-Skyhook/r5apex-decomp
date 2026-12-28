// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_buffer_purge.h"

extern BufferCleanup::Buffer g_buffer_1634F44D0;

// @decomp va=0x14035d440 symbol=Network_PurgeBuffer_1634F44D0 status=cleaned name=Network::PurgeBuffer_1634F44D0 subsys=network
extern "C" DECOMP_NOINLINE void Network_PurgeBuffer_1634F44D0()
{
    BufferCleanup::Purge(g_buffer_1634F44D0);
}
