// Network system exact MD5 buffer hash and temporary message formatter helpers.
#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>

namespace AgW2jNetTwins
{
struct MD5Context
{
    u32 buf[4];
    u32 bits[2];
    u8 in[64];
};
static_assert(sizeof(MD5Context) == 0x58, "MD5Context size");

struct BufferSlice
{
    const void* data;
    u8 pad08[0x10];
    u32 len;
};

extern "C"
{
    void MD5_Update_14046E940(void* ctx, const void* buf, u32 len);
    void MD5_Transform_14046E150(u32 state[4], const u8 block[64]);

    extern u8 g_DisableLog_162C61208;
    u64* PrintfOptions_1401B5A00();
    int Vsnprintf_1411ABF48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);
}
} // namespace AgW2jNetTwins

using namespace AgW2jNetTwins;

// @decomp va=0x14035c800 size=246 status=cleaned symbol=MD5_HashSlice_14035C800
extern "C" DECOMP_NOINLINE void MD5_HashSlice_14035C800(const BufferSlice* slice, u64* outHash)
{
    MD5Context ctx;
    ctx.buf[0] = 0x67452301u;
    ctx.buf[1] = 0xefcdab89u;
    ctx.buf[2] = 0x98badcfeu;
    ctx.buf[3] = 0x10325476u;
    ctx.bits[0] = 0;
    ctx.bits[1] = 0;

    MD5_Update_14046E940(&ctx, slice->data, slice->len);

    u32 count = (ctx.bits[0] >> 3) & 0x3f;
    u8* p = ctx.in + count;
    *p++ = 0x80;
    count = 63 - count;
    if (count < 8)
    {
        memset(p, 0, count);
        MD5_Transform_14046E150(ctx.buf, ctx.in);
        memset(ctx.in, 0, 56);
    }
    else
    {
        memset(p, 0, count - 8);
    }
    *reinterpret_cast<u32*>(ctx.in + 56) = ctx.bits[0];
    *reinterpret_cast<u32*>(ctx.in + 60) = ctx.bits[1];
    MD5_Transform_14046E150(ctx.buf, ctx.in);

    u64 digest = *reinterpret_cast<u64*>(ctx.buf);
    *outHash = (digest & 0x0FFFFFFFFFFFFFFFULL) | 0xA000000000000000ULL;
}

// @decomp va=0x140314900 size=114 status=cleaned symbol=FormatTempMsg_140314900
extern "C" DECOMP_NOINLINE void FormatTempMsg_140314900(void*, void*, const char* format, ...)
{
    if (!g_DisableLog_162C61208)
    {
        const char* message = format;
        va_list args;
        va_start(args, format);
        char buffer[4096];
        const auto savedArgs = args;
        const u64 options = *PrintfOptions_1401B5A00() | 1;
        Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
        va_end(args);
    }
}
