// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// --- Merged from net_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine: Network server client activation and dynamic-light allocation hooks.

// =============================================================================
// 0x140308850 CClient::vfunc_4
// =============================================================================
struct CClientObj4
{
    u8 pad00[0x5a1];
    u8 flag5a1;         // +0x5a1
    u8 pad5a2[0x49e72];
    s32 slotId;         // +0x4a414
};

extern s32 g_ServerNextClientId;     // 0x16073ae10
extern void* g_pLastConnectedClient; // 0x14b37d070

// @decomp va=0x140308850 symbol=CClient_vfunc_4 status=cleaned name=CClient::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CClient_vfunc_4(CClientObj4* self)
{
    s32 n = g_ServerNextClientId;
    self->slotId = n - 1;
    g_pLastConnectedClient = self;
    self->flag5a1 = 1;
}

// =============================================================================
// 0x1402c0bc0 Dlight_AllocSlot
// =============================================================================
struct ConVarIntL { u8 pad00[0x6c]; s32 value; };
struct Dlight80L { u8 pad00[0x2c]; s32 key; u8 pad30[0x20]; };
extern Dlight80L g_Dlights2c0[];     // 0x16073a2c0
extern ConVarIntL* g_pDlightCv2c0;   // 0x1418093f8
extern u32 g_DlightMask2c0;          // 0x14b37bd20

extern "C" s32 __fastcall Dlight_FindSlot_Real(s32 key, s32 unused2, s32 keyCopy); // 0x1402c0980
static DECOMP_NOINLINE s32 __fastcall Dlight_FindSlot_Stub(s32 key, s32 /*unused2*/, s32 keyCopy)
{
    return Dlight_FindSlot_Real(key, 0, keyCopy);
}

extern "C" __declspec(dllexport) s32 __cdecl _ag_w6d_keep_dlight_stub(s32 a, s32 b, s32 c)
{
    return Dlight_FindSlot_Stub(a, b, c);
}

// @decomp va=0x1402c0bc0 symbol=Dlight_AllocSlot status=cleaned name=sub_1402c0bc0 subsys=network
extern "C" DECOMP_NOINLINE Dlight80L* __fastcall Dlight_AllocSlot(s32 key)
{
    s32 idx = Dlight_FindSlot_Stub(key, 0, key);
    Dlight80L* dl = &g_Dlights2c0[idx];
    memset(dl, 0, sizeof(*dl));
    dl->key = key;
    if (g_pDlightCv2c0->value != 0)
        g_DlightMask2c0 |= (1u << idx);
    return dl;
}
} // namespace ag_u0

// --- Merged from net_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Network: Memory-allocated buffer destructor, spinlock free, and server accept check.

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
} // namespace ag_u1
