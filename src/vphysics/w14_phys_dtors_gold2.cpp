// Physics VTF multi-container destructor

#include "tier0/platform.h"

namespace VtfTextureDtorImpl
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

    extern "C" const char g_vtbl_5a0f00_a[];
    extern "C" const char g_vtbl_5a0f00_b[];
    extern "C" void (*g_pfn_5a0f00)(void*, bool);
    extern "C" void VTF_ReleaseSlotTables_1405a1570(void* self);

    struct VTFObj5a0f00
    {
        const char* vtbl;     // +0x00
        u8 pad08[0x4C];
        s32 m_nFlag54;        // +0x54
        u8 pad58[0x10];
        void* m_pBuf68;       // +0x68
        UtlMem<u8> m_mem70;   // +0x70
        s32 m_size88;         // +0x88
        u8 pad8c[0x14];
        UtlMem<u8> m_memA0;   // +0xA0
        s32 m_sizeB8;         // +0xB8
        u32 padbc;
        UtlMem<u8> m_memC0;   // +0xC0
        s32 m_sizeD8;         // +0xD8
        u32 paddc;
        UtlMem<u8> m_memE0;   // +0xE0
        s32 m_sizeF8;         // +0xF8
    };
}

using namespace VtfTextureDtorImpl;

// @decomp va=0x1405a0f00 symbol=CVTFTexture_Dtor status=cleaned name=CVTFTexture::~CVTFTexture subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_Dtor(VTFObj5a0f00* __restrict self)
{
    self->vtbl = g_vtbl_5a0f00_a;
    g_pfn_5a0f00(self, true);
    if (self->m_nFlag54)
    {
        void* p = self->m_pBuf68;
        MemAlloc()->Free(p);
    }
    self->m_pBuf68 = nullptr;
    self->m_nFlag54 = 0;
    VTF_ReleaseSlotTables_1405a1570(self);
    self->m_sizeF8 = 0;
    self->m_memE0.Purge();
    self->m_memE0.Purge();
    self->m_sizeD8 = 0;
    self->m_memC0.Purge();
    self->m_memC0.Purge();
    self->m_sizeB8 = 0;
    self->m_memA0.Purge();
    self->m_memA0.Purge();
    self->m_size88 = 0;
    self->m_mem70.Purge();
    self->m_mem70.Purge();
    self->vtbl = g_vtbl_5a0f00_b;
}
