#include "tier1/utlmemory.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct PointerVector : CUtlMemory<void*>
{
    s64 m_nInitSize;
    void* storage[16];
    s64 m_Size;
};

extern "C" void Grow_1406B65D0(CUtlMemory<void*>*, s64);
}

// @decomp va=0x1408fe730 symbol=AddPointerSlot_1408FE730 status=cleaned name=AddPointerSlot subsys=client_entities
extern "C" DECOMP_NOINLINE void AddPointerSlot_1408FE730(PointerVector* self)
{
    s64 grow = self->m_Size - self->m_nAllocationCount + 1;
    if (grow > 0)
    {
        u64 selfValue;
        _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
        self = reinterpret_cast<PointerVector*>(selfValue);
        if (self->m_nGrowSize < 0)
        {
            self->m_nGrowSize = self->m_nInitSize;
            if (self->m_nAllocationCount != 0)
            {
                size_t bytes = size_t(self->m_nAllocationCount) * sizeof(void*);
                _ReadWriteBarrier();
                void** p = static_cast<void**>(MemAlloc_Get()->AllocImpl(bytes));
                memmove(p, self->m_pMemory, bytes);
                self->m_pMemory = p;
            }
            else
            {
                self->m_pMemory = nullptr;
            }
        }
        Grow_1406B65D0(self, grow);
        ++self->m_Size;
    }
    else
    {
        ++self->m_Size;
    }
}
