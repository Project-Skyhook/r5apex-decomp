// Shared combat: purges combat record storage.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct CombatRecords
{
    BufferCleanup::Buffer memory;
    unsigned char pad[0xe0 - sizeof(BufferCleanup::Buffer)];
    long long count;
};
}

// @decomp va=0x140fdfb60 symbol=PurgeCombatRecords_140FDFB60 status=cleaned name=PurgeCombatRecords subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PurgeCombatRecords_140FDFB60(CombatRecords* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
