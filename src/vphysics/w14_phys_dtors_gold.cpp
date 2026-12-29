// Physics multi-container destructors and process release

#include "tier0/platform.h"

namespace PhysDtorsW14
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

    // 0x1405aa490 (525 B)
    extern "C" const char g_vtbl_5aa490[];
    extern "C" void Fn_14083b410(void* p);
    struct Obj5aa490
    {
        const char* vtbl;   // +0x00
        u8 pad08[0x228];
        UtlMem<u8> m_mem1;  // +0x230
        s32 m_size1;        // +0x248
        u32 pad24c;
        UtlMem<u8> m_mem2;  // +0x250
        s32 m_size2;        // +0x268
        u32 pad26c;
        UtlMem<u8> m_mem3;  // +0x270
        s32 m_size3;        // +0x288
    };

    // 0x140597c80 (512 B)
    extern "C" void Fn_14059a7b0(void* p);
    extern "C" void Fn_14059a070(void* p);
    extern "C" const char g_vtbl_597c80[];
    struct Obj597c80
    {
        const char* vtbl;    // +0x00
        UtlMem<u8> m_mem08;  // +0x08
        s32 m_size20;        // +0x20
        u32 pad24;
        UtlMem<u8> m_mem28;  // +0x28
        s32 m_size40;        // +0x40
        u8 pad44[0x14];
        u8 sub58[0x78];      // +0x58
        UtlMem<u8> m_memD0;  // +0xD0
        u8 padE8[0x48];
        UtlMem<u8> m_mem130; // +0x130
    };

    // 0x14059ee70 (375 B) - CProcess::Release
    struct ProcessPool
    {
        u8 pad00[0x08];
        u8 m_list[0x28];   // +0x08
        void* m_pFreeHead; // +0x30
    };
    struct ProcessFreeNode
    {
        u8 pad00[0x10];
        void* m_pNext; // +0x10
    };
    extern "C" void (__stdcall *g_pfnCloseHandle)(void*);
    extern "C" void ListRemove_14059fb30(void* list, void* node);
    extern "C" void FreeSized_14117fcf0(void* p, u64 sz);
    struct ProcessObj
    {
        virtual void v0() = 0;
        virtual void Stop() = 0;  // +0x08
        void* h08;                // +0x08
        void* h10;                // +0x10
        void* h18;                // +0x18
        void* h20;                // +0x20
        void* h28;                // +0x28
        void* h30;                // +0x30
        u8 pad38[0x08];
        UtlMem<u8> m_buf40;       // +0x40
        s64 m_len58;              // +0x58
        u32 m_flags;              // +0x60
        u8 pad64[0x1C];
        UtlMem<u8> m_buf80;       // +0x80
        u8 pad98[0x58];
        UtlMem<u8> m_bufF0;       // +0xF0
        u8 pad108[0x40];
        ProcessPool* m_pPool;     // +0x148
        ProcessFreeNode* m_pNode; // +0x150
    };
}

using namespace PhysDtorsW14;

// @decomp va=0x1405aa490 symbol=Obj5aa490_Dtor_5aa490 status=matched name=sub_1405aa490 subsys=physics
extern "C" DECOMP_NOINLINE void Obj5aa490_Dtor_5aa490(Obj5aa490* __restrict self)
{
    self->m_size3 = 0;
    self->m_mem3.Purge();
    self->m_mem3.Purge();
    self->m_size2 = 0;
    self->m_mem2.Purge();
    self->m_mem2.Purge();
    self->m_size1 = 0;
    self->m_mem1.Purge();
    self->m_mem1.Purge();
    self->vtbl = g_vtbl_5aa490;
    Fn_14083b410(self);
}

// @decomp va=0x140597c80 symbol=Obj597c80_Dtor_597c80 status=matched name=sub_140597c80 subsys=physics
extern "C" DECOMP_NOINLINE void Obj597c80_Dtor_597c80(Obj597c80* __restrict self)
{
    Fn_14059a7b0(&self->m_mem130);
    self->m_mem130.Purge();
    self->m_mem130.Purge();
    self->m_memD0.Purge();
    Fn_14059a070(self->sub58);
    self->m_size40 = 0;
    self->m_mem28.Purge();
    self->m_mem28.Purge();
    self->m_size20 = 0;
    self->m_mem08.Purge();
    self->m_mem08.Purge();
    self->vtbl = g_vtbl_597c80;
}

// @decomp va=0x14059ee70 symbol=Process_Release_59ee70 status=matched name=CProcess::Release subsys=physics
extern "C" DECOMP_NOINLINE void Process_Release_59ee70(ProcessObj* __restrict self)
{
    if ((self->m_flags & 8) == 0)
        self->Stop();
    g_pfnCloseHandle(self->h28);
    g_pfnCloseHandle(self->h30);
    g_pfnCloseHandle(self->h08);
    g_pfnCloseHandle(self->h10);
    g_pfnCloseHandle(self->h18);
    g_pfnCloseHandle(self->h20);
    ProcessFreeNode* node = self->m_pNode;
    ProcessPool* pool = self->m_pPool;
    ListRemove_14059fb30(pool->m_list, node);
    node->m_pNext = pool->m_pFreeHead;
    pool->m_pFreeHead = node;
    self->m_bufF0.Purge();
    self->m_buf80.Purge();
    self->m_len58 = 0;
    self->m_buf40.Purge();
    FreeSized_14117fcf0(self, 0x158);
}
