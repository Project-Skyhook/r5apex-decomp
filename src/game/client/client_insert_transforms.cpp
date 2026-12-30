#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"
#include "mathlib/vmatrix.h"
#include <string.h>
#include <intrin.h>

namespace
{
extern "C" matrix3x4_t* ReallocAligned_140461230(matrix3x4_t*, size_t);

static FORCEINLINE void GrowTransforms(CUtlMemory<matrix3x4_t>& storage, s64 requested)
{
    if (storage.m_nGrowSize < 0)
        return;
    s64 count = UtlMemory_CalcNewAllocationCount(storage.m_nAllocationCount, storage.m_nGrowSize,
        requested, sizeof(matrix3x4_t));
    storage.m_nAllocationCount = count;
    size_t bytes = count * sizeof(matrix3x4_t);
    if (storage.m_pMemory)
        storage.m_pMemory = ReallocAligned_140461230(storage.m_pMemory, bytes);
    else
    {
        constexpr size_t alignmentMask = 15;
        constexpr size_t headerSpace = alignmentMask + sizeof(void*);
        void* raw = MemAlloc_Get()->AllocImpl(bytes + headerSpace);
        void* original = PointerOps::ThroughSimd(raw);
        if (original)
        {
            u64 address;
            _addcarry_u64(0, reinterpret_cast<u64>(raw), headerSpace, &address);
            address &= ~uintptr_t(alignmentMask);
            reinterpret_cast<void**>(address)[-1] = original;
            raw = reinterpret_cast<void*>(address);
        }
        storage.m_pMemory = static_cast<matrix3x4_t*>(raw);
    }
}
}

// @decomp va=0x1406ba1d0 symbol=InsertClientTransforms_1406BA1D0 status=cleaned name=InsertClientTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE int InsertClientTransforms_1406BA1D0(CUtlVector<matrix3x4_t>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    s64 requested = self->m_Size + n;
    if (requested - self->m_Memory.NumAllocated() > 0)
        GrowTransforms(self->m_Memory, requested);
    self->m_Size += n;
    s64 remaining = self->m_Size - index - n;
    if (remaining > 0 && n > 0)
        memmove(self->Base() + (index + n), self->Base() + index, remaining * sizeof(matrix3x4_t));
    return index;
}
