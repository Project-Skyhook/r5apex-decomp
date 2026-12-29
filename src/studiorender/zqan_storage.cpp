#include "tier0/platform.h"


namespace AnimStorage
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

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = g_pMemAlloc;
                    if (!a)
                    {
                        a = CreateGlobalMemAlloc();
                        g_pMemAlloc = a;
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    extern "C" void Fn_1406b3190(void* p);
    extern "C" const char g_vtbl_1413EA028[];
    extern "C" void Fn_14083b410(void* p);
    struct Container
    {
        const char* vtbl;
        u8 pad08[0x10];
        UtlMem<u8> m_mem;
    };

}

using namespace AnimStorage;

// @decomp va=0x1407eccd0 symbol=AnimStorage_Destroy_1407ECCD0 status=cleaned name=sub_1407eccd0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimStorage_Destroy_1407ECCD0(Container* __restrict self)
{
    Fn_1406b3190(&self->m_mem);
    self->m_mem.Purge();
    self->vtbl = g_vtbl_1413EA028;
    Fn_14083b410(&self->vtbl);
}


