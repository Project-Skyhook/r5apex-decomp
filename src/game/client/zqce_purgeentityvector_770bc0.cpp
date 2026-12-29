#include "tier1/utl_buffer_purge.h"

namespace
{
struct EntityVector
{
    char prefix[0x10];
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140770bc0 symbol=PurgeEntityVector_140770BC0 status=cleaned name=sub_140770bc0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeEntityVector_140770BC0(EntityVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
