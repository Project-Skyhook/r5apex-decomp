// @decomp-flags /GA
// @decomp-remove-flags /GT
// Exact client_entities TLS-gated formatted logging helpers (wave 6I).
#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

extern "C" {
#pragma comment(linker, "/include:g_AgW6iTlsPad0C")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW6iTlsPad0C[0x0C] = {};
#pragma comment(linker, "/alternatename:g_tlsJobId_w6i=g_AgW6iTlsVal0C")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) u32 g_AgW6iTlsVal0C = 0;
extern __declspec(thread) u32 g_tlsJobId_w6i;
}

namespace
{
extern "C" {
    void* sub_1401b5a00();
    int sub_1411abf48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);
    u32 (*g_pfnGetThreadId_8dd)();
    extern u32 g_mainThreadId_8dd;
    extern u32 g_altThreadId_8dd;
    extern u32 g_tlsInit_8dd;
    void* sub_140c44b60();
    void sub_141057610(void* obj, const char* msg);
    void sub_140464c60(const char* msg);
}

static __forceinline int VsnPrintf_w6it(char* buf, size_t maxLen, const char* fmt, va_list ap)
{
    u64* opts = static_cast<u64*>(sub_1401b5a00());
    int n = sub_1411abf48(*opts | 1, buf, maxLen, fmt, nullptr, ap);
    return (n < 0) ? -1 : n;
}
} // namespace

// @decomp va=0x1408ddb70 size=251 status=cleaned symbol=DevWarning_8ddb70
extern "C" DECOMP_NOINLINE void DevWarning_8ddb70(const char* fmt, ...)
{
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    int n = VsnPrintf_w6it(buf, sizeof(buf) - 1, fmt, args);
    va_end(args);
    buf[sizeof(buf) - 1] = '\0';
    if (static_cast<u32>(n) > 0x3FEu)
        buf[0x3FE] = '\0';

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
        buf[len - 1] = '\0';

    if (g_pfnGetThreadId_8dd() == g_mainThreadId_8dd ||
        (g_pfnGetThreadId_8dd() == g_altThreadId_8dd && g_tlsInit_8dd == g_tlsJobId_w6i))
    {
        u8* ctx = static_cast<u8*>(sub_140c44b60());
        if (ctx && *reinterpret_cast<s32*>(ctx + 0x34) > 0)
            sub_141057610(ctx, buf);
    }
}

// @decomp va=0x1408ddc70 size=271 status=cleaned symbol=DevMsg_8ddc70
extern "C" DECOMP_NOINLINE void DevMsg_8ddc70(const char* fmt, ...)
{
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    int n = VsnPrintf_w6it(buf, sizeof(buf) - 1, fmt, args);
    va_end(args);
    buf[sizeof(buf) - 1] = '\0';
    if (static_cast<u32>(n) > 0x3FEu)
        buf[0x3FE] = '\0';

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
        buf[len - 1] = '\0';

    if (g_pfnGetThreadId_8dd() == g_mainThreadId_8dd ||
        (g_pfnGetThreadId_8dd() == g_altThreadId_8dd && g_tlsInit_8dd == g_tlsJobId_w6i))
    {
        u8* ctx = static_cast<u8*>(sub_140c44b60());
        if (ctx && *reinterpret_cast<s32*>(ctx + 0x34) > 0)
        {
            sub_141057610(ctx, buf);
            return;
        }
    }
    sub_140464c60(buf);
}
