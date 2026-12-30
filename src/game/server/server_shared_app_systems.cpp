// @decomp-flags /EHs
#include "tier1/utlmemory.h"

namespace SharedAppSystemsDtor
{
extern "C" void* g_Vtbl_14151E8E8[];
extern "C" void FreeSized_14117FCF0(void*, size_t);

struct UtlMemory : CUtlMemory<void*>
{
    FORCEINLINE void Purge()
    {
        if (m_nGrowSize < 0)
            return;
        if (m_pMemory)
        {
            IMemAlloc* alloc = MemAlloc_Get();
            alloc->FreeImpl(m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }

    ~UtlMemory() noexcept(false)
    {
        Purge();
    }
};

struct UtlVector
{
    UtlMemory storage;
    s32 count;
    ~UtlVector() noexcept(false)
    {
        count = 0;
        storage.Purge();
    }
};

struct SharedAppSystems
{
    void** vtable;
    UtlVector systems;
    ~SharedAppSystems() noexcept(false)
    {
        vtable = g_Vtbl_14151E8E8;
    }
};
static_assert(sizeof(SharedAppSystems) == 0x28, "System list size");
}

// @decomp va=0x140d5fdb0 size=219 symbol=CServerDLLSharedAppSystems_ScalarDtor_140D5FDB0 status=cleaned name=CServerDLLSharedAppSystems::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerDLLSharedAppSystems_ScalarDtor_140D5FDB0(SharedAppSystemsDtor::SharedAppSystems* self, u32 flags)
{
    using namespace SharedAppSystemsDtor;
    self->~SharedAppSystems();
    if (flags & 1)
        FreeSized_14117FCF0(self, 0x28);
    return self;
}
