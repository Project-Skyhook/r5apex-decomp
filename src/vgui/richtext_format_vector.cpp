// @decomp-ltcg
#include <intrin.h>
#include <new>
#include "tier1/utlvector.h"

namespace
{
struct RichTextFormat
{
    byte data[0x1c];
};

struct PanelRecord
{
    byte data[0x30];
};

FORCEINLINE IMemAlloc* RecordAllocator()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
FORCEINLINE void GrowTo(CUtlMemory<T>& memory, s64 num)
{
    if (memory.m_nGrowSize < 0)
        return;
    s64 nAllocationRequested = num;
    s64 nNew = UtlMemory_CalcNewAllocationCount(memory.m_nAllocationCount, memory.m_nGrowSize, nAllocationRequested, sizeof(T));
    if (nNew < nAllocationRequested)
    {
        if (nNew == 0 && nAllocationRequested < 0)
            nNew = -1;
        else
            while (nNew < nAllocationRequested)
                nNew = (nNew + nAllocationRequested) / 2;
    }
    memory.m_nAllocationCount = nNew;
    if (memory.m_pMemory)
        memory.m_pMemory = (T*)RecordAllocator()->ReallocImpl(memory.m_pMemory, memory.m_nAllocationCount * sizeof(T));
    else
    {
        size_t nBytes = memory.m_nAllocationCount * sizeof(T);
        memory.m_pMemory = (T*)RecordAllocator()->AllocImpl(nBytes);
    }
}
}

// @decomp va=0x1404e1af0 symbol=RichTextFormatVec_AddToTail_1404E1AF0 status=cleaned name=RichTextFormatVec_AddToTail subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 RichTextFormatVec_AddToTail_1404E1AF0(CUtlVector<RichTextFormat>* self, const RichTextFormat* src)
{
    s32 elem = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->m_Size));
    s64 need = (s64)(elem + 1) - self->m_Memory.m_nAllocationCount;
    if (need > 0)
        GrowTo(self->m_Memory, (s64)(elem + 1));
    self->m_Size++;
    self->m_Memory.m_pMemory[elem] = *src;
    return elem;
}

// @decomp va=0x1404a8040 symbol=UtlVec48_AddToTail_1404A8040 status=cleaned name=UtlVec48_AddToTail subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 UtlVec48_AddToTail_1404A8040(CUtlVector<PanelRecord>* self, const PanelRecord* __restrict src)
{
    s32 elem = _mm_cvtsi128_si32(_mm_cvtsi32_si128(self->m_Size));
    s64 need = (s64)(elem + 1) - self->m_Memory.m_nAllocationCount;
    if (need > 0)
        GrowTo(self->m_Memory, (s64)(elem + 1));
    self->m_Size++;
    new (&self->m_Memory.m_pMemory[elem]) PanelRecord(*src);
    return elem;
}
