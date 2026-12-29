// Source Engine: Streaming memory copy and render format code mapping helpers.
#include "tier0/platform.h"
#include <emmintrin.h>

extern "C" {
    void Render_MemcpyFallback(void* dst, const void* src, u64 size); // 0x14119e100
}

// @decomp va=0x1403ccdd0 symbol=Render_StreamCopy status=cleaned name=sub_1403ccdd0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_StreamCopy(u8* dst, const u8* src, u64 size)
{
    if (!size)
        return;
    if ((((u64)dst | (u64)src) & 0xf) == 0)
    {
        u64 bulk = size & ~0x7full;
        u8* end = dst + bulk;
        while (dst < end)
        {
            _mm_stream_ps((float*)(dst + 0x00), _mm_loadu_ps((const float*)(src + 0x00)));
            _mm_stream_ps((float*)(dst + 0x10), _mm_loadu_ps((const float*)(src + 0x10)));
            _mm_stream_ps((float*)(dst + 0x20), _mm_loadu_ps((const float*)(src + 0x20)));
            _mm_stream_ps((float*)(dst + 0x30), _mm_loadu_ps((const float*)(src + 0x30)));
            _mm_stream_ps((float*)(dst + 0x40), _mm_loadu_ps((const float*)(src + 0x40)));
            _mm_stream_ps((float*)(dst + 0x50), _mm_loadu_ps((const float*)(src + 0x50)));
            _mm_stream_ps((float*)(dst + 0x60), _mm_loadu_ps((const float*)(src + 0x60)));
            _mm_stream_ps((float*)(dst + 0x70), _mm_loadu_ps((const float*)(src + 0x70)));
            src += 0x80;
            dst += 0x80;
        }
        size -= bulk;
    }
    if (size)
        Render_MemcpyFallback(dst, src, size);
}

// @decomp va=0x140410d80 symbol=Render_MapFormatCode status=cleaned name=sub_140410d80 subsys=rendering
extern "C" DECOMP_NOINLINE s32 Render_MapFormatCode(s32 code)
{
    if (code >= 1 && code <= 4)
        return 3;
    if (code >= 0xf && code <= 0x12)
        return 0x11;
    if (code >= 9 && code <= 0xe)
        return 0xc;
    if (code >= 0x1b && code <= 0x20)
        return 0x1e;
    if (code >= 0x27 && code <= 0x2b)
        return 0x2a;
    if (code >= 0x30 && code <= 0x34)
        return 0x32;
    if (code >= 0x35 && code <= 0x3b)
        return 0x39;
    if (code >= 0x3c && code <= 0x40)
        return 0x3e;
    if (code >= 0x46 && code <= 0x54)
        return code;
    if (code >= 0x5e && code <= 0x63)
        return code;
    if (code == 0x41)
        return 0x41;
    return 0;
}
