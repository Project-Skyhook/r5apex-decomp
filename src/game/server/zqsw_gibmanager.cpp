// Server world: destroys and frees a CGameGibManager entity.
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


extern "C" void DestroyEntity_140CE49C0(void*);
extern "C" void FreeSized_1401B3280(void*, size_t);

extern "C" void ClearGibs_140C8DB80(void*);
extern "C" byte methods_1414F0D70[];
extern "C" byte* g_GibManager_14D4EA688;

// @decomp va=0x140c0e2d0 symbol=DeleteGibManager_140C0E2D0 status=cleaned name=CGameGibManager::vfunc_1 subsys=server_and_world
extern "C" void* DeleteGibManager_140C0E2D0(byte* self, u32 flags)
{
    *reinterpret_cast<void**>(self) = methods_1414F0D70;
    g_GibManager_14D4EA688 = g_GibManager_14D4EA688 == self ? nullptr : g_GibManager_14D4EA688;
    auto* gibs = reinterpret_cast<UtlMemTrigger<byte>*>(self + 0xb10);
    ClearGibs_140C8DB80(gibs);
    gibs->Purge();
    DestroyEntity_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetMemAllocTrigger()->Free(self);
        else
            FreeSized_1401B3280(self, 0xb50);
    }
    return self;
}
