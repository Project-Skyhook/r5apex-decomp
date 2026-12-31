// @decomp va=0x140267120 symbol=NET_SendOOBPrintf_140267120 status=cleaned subsys=engine_core
// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include <cstdarg>
#include <string.h>

namespace
{
extern "C" unsigned __int64* CRT_PrintfOptions_1401B5A00();
extern "C" int CRT_vsnprintf_1411ABF48(unsigned __int64 opts, char* buf, size_t maxCount, const char* fmt, void* locale, va_list ap);
extern "C" void SendRaw(void*, s32, const void*, const char*, s32, bool, bool);

static DECOMP_NOINLINE void SendPacket_140266CE0(void* chan, s32 sock, const void* adr, const char* data, s32 length, void*, bool compress, s32, bool encrypt)
{
    SendRaw(chan, sock, adr, data, length, compress, encrypt);
}

__forceinline int VsnprintfImpl(char* buf, size_t maxCount, const char* fmt, va_list ap)
{
    int n = CRT_vsnprintf_1411ABF48(*CRT_PrintfOptions_1401B5A00() | 1, buf, maxCount, fmt, nullptr, ap);
    u32 rn = (n < 0) ? static_cast<u32>(-1) : static_cast<u32>(n);
    char c = buf[maxCount - 1];
    if (IndexOps::ThroughCarry(rn) > static_cast<u32>(maxCount - 1))
        c = '\0';
    buf[maxCount - 1] = c;
    return n;
}
} // namespace

__declspec(dllexport) void SendQueryPacket_140267120_Anchor(void* chan, s32 sock, const void* adr, const char* data, s32 length, bool compress, bool encrypt)
{
    SendPacket_140266CE0(chan, sock, adr, data, length, nullptr, compress, 0, encrypt);
}

extern "C" DECOMP_NOINLINE void NET_SendOOBPrintf_140267120(s32 sock, const void* addr, const char* fmt, ...)
{
    char buf[1200];
    va_list ap;
    va_start(ap, fmt);
    VsnprintfImpl(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    s32 len = static_cast<s32>(strlen(buf)) + 1;
    SendPacket_140266CE0(nullptr, sock, addr, buf, len, nullptr, false, 0, false);
}
