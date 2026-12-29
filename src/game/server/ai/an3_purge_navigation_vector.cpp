// Server AI purge navigation vector.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct NavigationVector
{
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140f3ea70 symbol=PurgeNavigationVector_140F3EA70 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PurgeNavigationVector_140F3EA70(NavigationVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
