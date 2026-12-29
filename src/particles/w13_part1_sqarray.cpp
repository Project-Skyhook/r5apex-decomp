// Squirrel formatted print binding helper used by particle scripts.

#include "tier0/platform.h"

struct SQSharedPrintW13
{
    u8 _pad00[0x4388];
    void (__cdecl *m_pPrintFn)(struct SQVMW13* pVM, const char* pFmt, ...); // +0x4388
};

struct SQVMW13
{
    u8 _pad00[0x60];
    SQSharedPrintW13* m_pSS; // +0x60
};

extern "C" s32 sqstd_format(void* pVM, s32 nArg, s32 nFlags, s32* pOutLen, const char** pOutStr);

// @decomp va=0x140b1e4c0 symbol=SQBase_FormatPrint_140b1e4c0 status=matched name=sub_140b1e4c0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBase_FormatPrint_140b1e4c0(SQVMW13* pVM, s32 nLen)
{
    const char* pStr = nullptr;
    s32 nArg = nLen;
    nLen = 0;
    if (sqstd_format(pVM, nArg, 1, &nLen, &pStr) < 0)
        return -1;
    auto pPrint = pVM->m_pSS->m_pPrintFn;
    if (pPrint)
        pPrint(pVM, "%s", pStr);
    return 0;
}
