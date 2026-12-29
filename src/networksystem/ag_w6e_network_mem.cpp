// @decomp-ltcg
// Network: Memory-allocated buffer destructor, spinlock free, and server accept check.
#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc_w6e {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc_w6e* g_pMemAlloc;                  // 0x14d40b538
    IMemAlloc_w6e* __cdecl CreateGlobalMemAlloc();      // 0x140462930
    extern s32 g_LobbyMode_w6e;                         // 0x14184500c
    extern s32 g_ServerState_w6e;                       // 0x16073ae08
    extern s32 g_MaxClients_w6e;                        // 0x16073b1bc
    extern u8 g_vtable_BufObj_w6e[];                    // 0x141329e00
}

struct NetClientSlot_w6e {
    s32 state;
    u8 pad04[0x4a4bc];
};
extern NetClientSlot_w6e g_Clients_w6e[];               // 0x16073b5b0

struct SpinPtr_w6e {
    void* ptr;          // +0x00
    u8 pad08[0x0c];
    volatile long lock; // +0x14
};

// @decomp va=0x140341080 symbol=SpinLock_FreePtr_w6e status=cleaned name=sub_140341080 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall SpinLock_FreePtr_w6e(SpinPtr_w6e* self)
{
    while (_InterlockedCompareExchange(&self->lock, 1, 0) != 0)
    {
    }
    if (self->ptr)
    {
        IMemAlloc_w6e* pAlloc = g_pMemAlloc;
        void* pMem = self->ptr;
        if (!pAlloc)
        {
            pAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc = pAlloc;
            pMem = self->ptr;
        }
        pAlloc->Free(pMem);
        self->ptr = nullptr;
    }
    _InterlockedExchange(&self->lock, 0);
}

static DECOMP_FORCEINLINE s32 GetConnectedClientCount_w6e()
{
    s32 count = 0;
    #pragma loop(no_vector)
    for (s32 i = 0; i < g_MaxClients_w6e; ++i)
    {
        if (g_Clients_w6e[i].state >= 2)
            ++count;
    }
    return count;
}

// @decomp va=0x14030a230 symbol=Server_CanAcceptCheck_w6e status=cleaned name=sub_14030a230 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall Server_CanAcceptCheck_w6e()
{
    bool busy = (g_LobbyMode_w6e == 3 && (GetConnectedClientCount_w6e() == 0 || g_Clients_w6e[0].state < 6));
    return g_ServerState_w6e != 3 && !busy;
}

struct UtlMem_w6e {
    void* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_w6e* pAlloc = g_pMemAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = CreateGlobalMemAlloc();
                    g_pMemAlloc = pAlloc;
                    pMem = m_pMemory;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct BufObj_w6e {
    void* vtbl;
    u8 pad08[0x80];
    UtlMem_w6e m_Memory;
    s64 m_nCount;
};

// @decomp va=0x1402d1230 symbol=BufObj_Dtor_w6e status=cleaned name=sub_1402d1230 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall BufObj_Dtor_w6e(BufObj_w6e* self)
{
    self->m_nCount = 0;
    self->m_Memory.Purge();
    self->vtbl = g_vtable_BufObj_w6e;
}
