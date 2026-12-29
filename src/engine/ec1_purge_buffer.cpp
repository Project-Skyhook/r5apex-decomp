#include "tier1/utl_buffer_purge.h"

// @decomp va=0x1401c1f20 symbol=PurgeBuffer_1401C1F20 status=matched name=sub_1401c1f20 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeBuffer_1401C1F20(BufferCleanup::Buffer* buffer)
{
    BufferCleanup::Purge(*buffer);
}
