// @decomp va=0x14034f5b0 symbol=StrAppendFmt_14034F5B0 status=cleaned subsys=network
#include "tier0/platform.h"
#include <cstdarg>
#include <string.h>

namespace
{
extern "C" unsigned __int64* CRT_PrintfOptions_1401B5A00();
extern "C" int CRT_vsnprintf_1411ABF48(unsigned __int64 opts, char* buf, size_t maxCount, const char* fmt, void* locale, va_list ap);
extern "C" char* CRT_strncat_1411BD6D0(char*, const char*, size_t);

__forceinline int VsnprintfImpl(char* buf, size_t maxCount, const char* fmt, va_list ap)
{
    return CRT_vsnprintf_1411ABF48(*CRT_PrintfOptions_1401B5A00() | 1, buf, maxCount, fmt, nullptr, ap);
}
} // namespace

extern "C" DECOMP_NOINLINE void StrAppendFmt_14034F5B0(char* dst, s32 dstSize, const char* fmt, ...)
{
    char buf[4096];
    memset(buf, 0, sizeof(buf));
    va_list ap;
    va_start(ap, fmt);
    VsnprintfImpl(buf, static_cast<size_t>(-1), fmt, ap);
    va_end(ap);
    s32 curLen = static_cast<s32>(strlen(dst));
    s64 remain = static_cast<s64>(dstSize - curLen);
    char* p = dst + curLen;
    CRT_strncat_1411BD6D0(p, buf, remain);
    if (remain > 0)
        p[remain - 1] = '\0';
}
