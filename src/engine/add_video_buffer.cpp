#include "tier1/utlvector.h"

namespace
{
FORCEINLINE IMemAlloc* GetAllocator()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct VideoBuffer
{
    u64 fields[9];
    u16 state;
    int tabs;
    s64 maxPut, offset;
    bool (*getOverflow)();
    bool (*putOverflow)(void*, s64);
    u32 flags;
};

}

extern "C" bool Engine_ReturnFalse();
extern "C" bool CUtlBuffer_EnsurePutCapacity(void*, s64);

static FORCEINLINE void GrowTo(CUtlMemory<VideoBuffer>& storage, s64 num)
{
    if (storage.m_nGrowSize < 0)
        return;
    s64 nAllocationRequested = num;
    s64 nNew = UtlMemory_CalcNewAllocationCount(storage.m_nAllocationCount, storage.m_nGrowSize, nAllocationRequested, (s64)sizeof(VideoBuffer));
    if (nNew < nAllocationRequested)
    {
        if (nNew == 0 && nAllocationRequested < 0)
            nNew = -1;
        else
        {
            while (nNew < nAllocationRequested)
                nNew = (nNew + nAllocationRequested) / 2;
        }
    }
    storage.m_nAllocationCount = nNew;
    if (storage.m_pMemory)
    {
        storage.m_pMemory = (VideoBuffer*)GetAllocator()->ReallocImpl(storage.m_pMemory, storage.m_nAllocationCount * sizeof(VideoBuffer));
    }
    else
    {
        size_t nBytes = storage.m_nAllocationCount * sizeof(VideoBuffer);
        storage.m_pMemory = (VideoBuffer*)GetAllocator()->AllocImpl(nBytes);
    }
}

static FORCEINLINE void InitStateFields(u16& state, u64& put, VideoBuffer& buffer)
{
    static_cast<volatile u16&>(state) = 0;
    put = 0;
    buffer.flags &= ~3u;
}

// @decomp va=0x1402b2e40 symbol=AddVideoBuffer_1402B2E40 status=cleaned name=AddVideoBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE int AddVideoBuffer_1402B2E40(CUtlVector<VideoBuffer>* __restrict buffers)
{
    int index = buffers->m_Size;
    s64 need = s64(index + 1) - buffers->m_Memory.m_nAllocationCount;
    if (need > 0)
        GrowTo(buffers->m_Memory, index + 1);
    ++buffers->m_Size;
    VideoBuffer& b = buffers->m_Memory.m_pMemory[index];
    b.fields[0] = 0;
    b.fields[1] = 0;
    b.fields[2] = 0;
    b.fields[3] = 0;
    b.fields[4] = 0;
    b.fields[5] = 0;
    b.fields[6] = 0;
    InitStateFields(b.state, b.fields[7], b);
    b.fields[8] = 0;
    b.tabs = 0;
    b.offset = 0;
    b.maxPut = 0;
    b.getOverflow = Engine_ReturnFalse;
    b.putOverflow = CUtlBuffer_EnsurePutCapacity;
    return index;
}
