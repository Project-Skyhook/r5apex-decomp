#include "game/shared/datamap_names.h"

namespace DataMapStorage
{
extern "C" void FreeSized_14117fcf0(void* p, u64 size);

// @decomp va=0x1405a81d0 symbol=PhysPtrVector_Dtor status=cleaned name=DataMapStorage::DestroyNames subsys=physics
extern "C" DECOMP_NOINLINE void PhysPtrVector_Dtor(Names* __restrict self)
{
    for (s32 i = 0; i < self->entries.Count(); ++i)
        FreeSized_14117fcf0(self->entries[i], 1);
    self->entries.Purge();
    self->entries.m_Memory.Purge();
}
}
