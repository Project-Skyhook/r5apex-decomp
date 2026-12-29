// Squirrel formatted warning command binding used by particle scripts.

#include "tier0/platform.h"

extern "C" s32 sqstd_format(void* pVM, s32 nArg, s32 nFlags, s32* pOutLen, const char** pOutStr);

// Formats Squirrel warning arguments via sqstd_format and returns 0 on success or -1 on error.
// @decomp va=0x140b1e530 symbol=SQVM_WarningCmd_140b1e530 status=cleaned name=SQVM_WarningCmd subsys=particles
extern "C" DECOMP_NOINLINE s32 SQVM_WarningCmd_140b1e530(void* pVM, s32 nLen)
{
    const char* pStr = nullptr;
    s32 nArg = nLen;
    nLen = 0;
    return sqstd_format(pVM, nArg, 1, &nLen, &pStr) >= 0 ? 0 : -1;
}
