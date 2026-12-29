// Source Engine tier0: CStdMemAlloc::vfunc_4 (CStdMemAlloc_FreeDebug) implementation.
#include "tier0/platform.h"

namespace
{
struct SBHPoolHeader_t;

struct SBHPoolEntry_t
{
    SBHPoolHeader_t* m_pPool;
    u8               m_pad08[0x38];
};

struct SBHHeap1_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x3BFF];
    u8             m_padF0010[0x38];
    u8*            m_pBase; // +0xF0048
};

struct SBHHeap2_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x1FF];
    u8             m_pad8010[0x38];
    u8*            m_pBase; // +0x8048
};

struct CStdMemAlloc
{
    void**      m_vtable;            // +0x0000
    u64         m_pad08;             // +0x0008
    u8          m_Heap1[0x10C0];     // +0x0010
    SBHHeap1_t* m_pHeap1Info;        // +0x10D0
    u64         m_pad10D8;           // +0x10D8
    u8          m_Heap2[0x10C0];     // +0x10E0
    SBHHeap2_t* m_pHeap2Info;        // +0x21A0
    u8          m_pad21A8[0x18];     // +0x21A8
    u8          m_CompactLock[0x28]; // +0x21C0
    bool        m_bInCompact;        // +0x21E8
};

}
extern "C" void SBH1_Free(void*, void*);
extern "C" void SBH2_Free(void*, void*);
extern "C" void CRT_Free(void*);

// @decomp va=0x1404620e0 symbol=CStdMemAlloc_FreeDebug status=cleaned name=CStdMemAlloc::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_FreeDebug(CStdMemAlloc* self, u8* pMem, const char*, int)
{
    if (!pMem)
        return;

    SBHHeap1_t* pH1 = self->m_pHeap1Info;
    u8* pBase1 = pH1->m_pBase;
    if (pMem >= pBase1 && (s64)(pMem - pBase1) < 0xF000000)
    {
        u64 idx = (u64)(pMem - pBase1) >> 14;
        if (idx < 0x3C00)
        {
            SBHPoolHeader_t* pPool = pH1->m_Entries[idx].m_pPool;
            if (pPool)
                SBH1_Free(pPool, pMem);
        }
        return;
    }

    SBHHeap2_t* pH2 = self->m_pHeap2Info;
    u8* pBase2 = pH2->m_pBase;
    if (pMem >= pBase2 && (s64)(pMem - pBase2) < 0x2000000)
    {
        u64 idx = (u64)(pMem - pBase2) >> 16;
        if (idx < 0x200)
        {
            SBHPoolHeader_t* pPool = pH2->m_Entries[idx].m_pPool;
            if (pPool)
                SBH2_Free(pPool, pMem);
        }
        return;
    }

    CRT_Free(pMem);
}

