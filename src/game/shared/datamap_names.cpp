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

// @decomp va=0x1405a8190 size=49 symbol=InitTextSource status=cleaned name=DataMapStorage::InitNames subsys=physics
extern "C" DECOMP_NOINLINE Names* InitTextSource(Names* self, const char* text)
{
    self->className = text;
    self->entries.m_Memory.m_pMemory = 0;
    self->entries.m_Memory.m_nAllocationCount = 0;
    self->entries.m_Memory.m_nGrowSize = 0;
    self->entries.m_Size = 0;
    size_t i = size_t(-1);
    _ReadBarrier();
    const char* start = self->className;
    do
    {
        ++i;
    } while (start[i]);
    self->length = i;
    return self;
}

// @decomp va=0x140b37c60 symbol=CreateDataMapName status=cleaned name=DataMapStorage::CreateName subsys=particles
extern "C" DECOMP_NOINLINE char* CreateDataMapName(Names* self, const char* suffix)
{
    const size_t slen = strlen(suffix);
    _ReadWriteBarrier();
    size_t total = self->length + slen;
    char* buf = static_cast<char*>(MemAlloc_Get()->AllocImpl(total + 1));
    char* data = WriteCursor(buf);
    strcpy(data, self->className);
    strcat(data, suffix);
    AppendName_1401B4AA0(&self->entries, &buf);
    return buf;
}
}
