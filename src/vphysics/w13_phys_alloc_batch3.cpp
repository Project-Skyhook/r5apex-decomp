// Physics container teardown helpers

#include "tier0/platform.h"

namespace PhysContainerTeardownImpl
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;
        s64 m_nAllocationCount;
        s64 m_nGrowSize;

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    MemAlloc()->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    extern "C" void FreeSized_14117fcf0(void* p, u64 sz);
    struct Obj5a81d0
    {
        u8 pad00[0x10];
        UtlMem<void*> m_mem; // +0x10
        s32 m_size;          // +0x28
    };

    extern "C" void Fn_14059a120(void* p, u8 flag);
    extern "C" void Fn_14059a460(void* p);
    extern "C" void Fn_1402da030(void* p);
    struct Obj59a070
    {
        UtlMem<u8> m_mem; // +0x00
        s32 m_size;       // +0x18
        s32 pad1c;
        u8 sub20[1];      // +0x20
    };
}

using namespace PhysContainerTeardownImpl;

// @decomp va=0x1405a81d0 symbol=PhysPtrVector_Dtor status=cleaned name=sub_1405a81d0 subsys=physics
extern "C" DECOMP_NOINLINE void PhysPtrVector_Dtor(Obj5a81d0* __restrict self)
{
    for (s32 i = 0; i < self->m_size; ++i)
        FreeSized_14117fcf0(self->m_mem.m_pMemory[i], 1);
    self->m_size = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
}

// @decomp va=0x14059a070 symbol=PhysContainer_Dtor status=cleaned name=sub_14059a070 subsys=physics
extern "C" DECOMP_NOINLINE void PhysContainer_Dtor(Obj59a070* __restrict self)
{
    Fn_14059a120(self, 0);
    Fn_14059a460(self->sub20);
    Fn_1402da030(self->sub20);
    self->m_size = 0;
    self->m_mem.Purge();
    self->m_mem.Purge();
}
