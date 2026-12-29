#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Server blended motor destruction
// ---------------------------------------------------------------------------

struct IMemAllocMotor
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocMotor* g_pMemAlloc_14D40B538;
extern "C" IMemAllocMotor* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocMotor* GetMemAllocMotor()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemMotor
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
struct UtlVecMotor
{
    UtlMemMotor<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct BlendedMotor
{
    byte base[0x100];
    UtlVecMotor<u8> m_Vec0;
    UtlVecMotor<u8> m_Vec1;
};
extern "C" void DestroyBase_140D2A600(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

// @decomp va=0x140d53dc0 symbol=DestroyMotor_140D53DC0 status=cleaned name=CAI_BlendedMotor::vfunc_1 subsys=server_and_world
extern "C" void* DestroyMotor_140D53DC0(BlendedMotor* pThis, u32 flags)
{
    pThis->m_Vec1.Destroy();
    pThis->m_Vec0.Destroy();
    DestroyBase_140D2A600(pThis);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            GetMemAllocMotor()->Free(pThis);
        else
            FreeSized_1401B3280(pThis, 0x1b8);
    }
    return pThis;
}

