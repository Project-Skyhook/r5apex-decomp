#include "tier1/utl_buffer_purge.h"

namespace
{
struct EntityVector
{
    char prefix[0x18];
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140bd47b0 symbol=PurgeEntityVector_140BD47B0 status=cleaned name=sub_140bd47b0 subsys=particles
extern "C" DECOMP_NOINLINE void PurgeEntityVector_140BD47B0(EntityVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
