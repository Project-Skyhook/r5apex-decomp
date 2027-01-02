#include "tier0/memalloc.h"
#include <intrin.h>

namespace {
template<typename T>
struct UtlVec
{
    T*  m_pMemory00;
    s64 m_nAlloc08;
    s64 m_nGrow10;
    s64 m_nInit18;
    u8  pad_20[0x40];
    s64 m_size60;
};

extern "C" {
    extern void* CopyMemory_14119E100(void* dst, const void* src, u64 size);
    extern void GrowAllocation_1401E9C50(UtlVec<s32>* vec, s64 n);
}

static FORCEINLINE void* MemAllocBytes(u64 sz)
{
    return MemAlloc_Get()->AllocImpl(sz);
}

}

// @decomp va=0x1408fe800 symbol=GrowIntegerVector_1408FE800 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void GrowIntegerVector_1408FE800(UtlVec<s32>* self, s64 num)
{
    s64 size = self->m_size60;
    s64 grow = size - self->m_nAlloc08 + num;
    _ReadBarrier();
    if (grow > 0)
    {
        if (self->m_nGrow10 < 0)
        {
            self->m_nGrow10 = self->m_nInit18;
            if (self->m_nAlloc08 != 0)
            {
                u64 bytes = (u64)self->m_nAlloc08 * sizeof(s32);
                s32* p = (s32*)MemAllocBytes(bytes);
                CopyMemory_14119E100(p, self->m_pMemory00, bytes);
                self->m_pMemory00 = p;
            }
            else
            {
                self->m_pMemory00 = nullptr;
            }
        }
        GrowAllocation_1401E9C50(self, grow);
        size = self->m_size60;
    }
    self->m_size60 = size + num;
}
