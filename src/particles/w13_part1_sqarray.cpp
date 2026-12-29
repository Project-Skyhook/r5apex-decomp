// Squirrel formatted print binding helper used by particle scripts.

#include "tier0/platform.h"

struct SQSharedPrintState
{
    u8 _pad00[0x4388];
    void (__cdecl *m_pPrintFn)(struct SQVMPrintCtx* pVM, const char* pFmt, ...); // +0x4388
};

struct SQVMPrintCtx
{
    u8 _pad00[0x60];
    SQSharedPrintState* m_pSS; // +0x60
};

extern "C" s32 sqstd_format(void* pVM, s32 nArg, s32 nFlags, s32* pOutLen, const char** pOutStr);

// Formats Squirrel arguments with sqstd_format and forwards the resulting string to the VM print callback.
// @decomp va=0x140b1e4c0 symbol=SQBase_FormatPrint_140b1e4c0 status=cleaned name=SQBase_FormatPrint subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBase_FormatPrint_140b1e4c0(SQVMPrintCtx* pVM, s32 nLen)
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
