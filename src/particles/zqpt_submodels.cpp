// Particles: clears and resets submodel entries on a viewmodel/entity.
#include "tier0/platform.h"
namespace
{
extern "C" void FreeSized_14117FCF0(void*, size_t);
extern "C" void* MemSet_14119FFD0(void*, int, size_t);
extern "C" size_t FormatCount_256(char*, const char*, ...);
extern "C" void AddSub1_140B512A0(void*, const char*, int);
extern "C" void AddSub2_140B506B0(void*, void*, int);

struct SubModels
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xfa6];
    void* m_pSub1000[8];    // +0x1000
    s32 m_nCount1040;       // +0x1040
    u8 _pad1044[0x04];
    void* m_pFree1048[16];  // +0x1048
    s32 m_nFreeCount10C8;   // +0x10c8
    u8 _pad10CC[0x04];
    u8* m_pSub10D0[8];      // +0x10d0
    s32 m_nCount1110;       // +0x1110
    u8 _pad1114[0x04];
    void* m_pFree1118[16];  // +0x1118
    s32 m_nFreeCount1198;   // +0x1198
};
}

// @decomp va=0x140b51730 symbol=ResetSubModels_140B51730 status=cleaned name=ResetSubModels subsys=particles
extern "C" DECOMP_NOINLINE void ResetSubModels_140B51730(SubModels* pVM, bool bClearFirst)
{
    if (bClearFirst)
    {
        for (s32 i = pVM->m_nFreeCount1198 - 1; i >= 0; --i)
        {
            FreeSized_14117FCF0(pVM->m_pFree1118[i], 0x31c);
            pVM->m_pFree1118[i] = pVM->m_pFree1118[--pVM->m_nFreeCount1198];
            pVM->m_pFree1118[pVM->m_nFreeCount1198] = nullptr;
        }
    }
    for (s32 i = 0; i < pVM->m_nCount1110; ++i)
    {
        u8* pItem = pVM->m_pSub10D0[i];
        char szBuf[0x100];
        MemSet_14119FFD0(szBuf, 0, sizeof(szBuf));
        FormatCount_256(szBuf, "%s %s %s", pItem + 0x140, pItem, pItem + 0x40);
        AddSub1_140B512A0(pVM, szBuf, 0);
    }
    for (s32 i = pVM->m_nFreeCount10C8 - 1; i >= 0; --i)
    {
        FreeSized_14117FCF0(pVM->m_pFree1048[i], 0x31c);
        pVM->m_pFree1048[i] = pVM->m_pFree1048[--pVM->m_nFreeCount10C8];
        pVM->m_pFree1048[pVM->m_nFreeCount10C8] = nullptr;
    }
    for (s32 i = 0; i < pVM->m_nCount1040; ++i)
    {
        AddSub2_140B506B0(pVM, pVM->m_pSub1000[i], 0);
    }
}
