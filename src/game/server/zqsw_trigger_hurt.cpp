#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Trigger cleanup
// ---------------------------------------------------------------------------

struct IMemAllocTrigger
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocTrigger* g_pMemAlloc_14D40B538;
extern "C" IMemAllocTrigger* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocTrigger* GetMemAllocTrigger()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemTrigger
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVecTrigger
{
    UtlMemTrigger<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct TriggerHurt
{
    byte base[0xd50];
    UtlVecTrigger<u8> m_Vec0;
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140E26BD0(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

// @decomp va=0x140deef10 symbol=DestroyTriggerHurt_140DEEF10 status=cleaned name=CTriggerHurt::vfunc_1 subsys=server_and_world
extern "C" void* DestroyTriggerHurt_140DEEF10(TriggerHurt* pThis, u32 flags)
{
    pThis->m_Vec0.Destroy();
    DestroyOutput_140D0D0C0(pThis->base + 0xd28);
    DestroyOutput_140D0D0C0(pThis->base + 0xd00);
    DestroyBase_140E26BD0(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocTrigger()->Free(pThis);
        else
            FreeSized_1401B3280(pThis, 0xd80);
    }
    return pThis;
}

