// @decomp-ltcg
// Source Engine server AI: CUtlVector AddToTail attachment helper.
#include "tier0/platform.h"

namespace AgW4lAiUtlVec
{
struct IMemAlloc_av
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C"
{
    IMemAlloc_av* g_pMemAlloc_14d40b538;
    IMemAlloc_av* InitMemAlloc_140462930();
}

static FORCEINLINE IMemAlloc_av* EnsureMem_av()
{
    IMemAlloc_av* p = g_pMemAlloc_14d40b538;
    if (!p)
    {
        p = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = p;
    }
    return p;
}

template <typename T, s64 InitCount>
struct UtlMem_av
{
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(EnsureMem_av()->Realloc(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        }
        else
        {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(EnsureMem_av()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = 4>
struct UtlVec_av
{
    UtlMem_av<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE void AddToTail(const T& elem)
    {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0)
            m_Memory.Grow(static_cast<s64>(idx + 1));
        m_Size++;
        m_Memory.m_pMemory[idx] = elem;
    }
};

struct Item_e85
{
    void** vtbl;
    u8 pad08[0x38];
    void* m_pOwner40; // +0x40
};

struct Holder_e85
{
    u8 pad00[0x5968];
    u8 m_sub5968[0xa8];
    UtlVec_av<void*, 4> m_vec; // +0x5a10
};
} // namespace AgW4lAiUtlVec

using namespace AgW4lAiUtlVec;

// @decomp va=0x140e85ef0 symbol=AiUtlVec_AttachItem_140E85EF0 status=cleaned name=sub_140e85ef0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AiUtlVec_AttachItem_140E85EF0(Holder_e85* self, Item_e85* item)
{
    void* p = item;
    self->m_vec.AddToTail(p);
    using Fn = void (__fastcall*)(void*, void*);
    reinterpret_cast<Fn>(item->vtbl[0x10 / 8])(item, self);
    item->m_pOwner40 = self ? self->m_sub5968 : nullptr;
}
