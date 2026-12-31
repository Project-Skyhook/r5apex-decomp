// @decomp va=0x14045e460 symbol=InitAllocatedMemory_14045E460 status=cleaned subsys=engine_core
#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
extern "C" u8 g_bCheckedCmdLine_16721506C;
extern "C" u8 g_bFillMemory_167208B0E;
extern "C" u8 g_bRandomizeMemory_167208B0F;
extern "C" u8 g_bTrackAllocs_14171A08B;
extern "C" u32 g_nRandOffset_14D40B530;
extern "C" const u8 g_RandBytes_141313A10[];
extern "C" const u32 g_FillPattern_1413139C8;
extern "C" const u8 g_FillPatternBytes_1413139CC[];

extern "C" __declspec(dllimport) const char* __stdcall GetCommandLineA();
extern "C" char* strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" int tolower_1411BC5AC(int);
extern "C" const char* strstr_14119E548(const char*, const char*);
extern "C" void* memcpy_14119E100(void*, const void*, size_t);
} // namespace

extern "C" DECOMP_NOINLINE void InitAllocatedMemory_14045E460(void* ptr, size_t size)
{
    if (!ptr)
        return;
    if (!g_bCheckedCmdLine_16721506C)
    {
        g_bCheckedCmdLine_16721506C = 1;
        g_bFillMemory_167208B0E = 0;
        const char* cmd = GetCommandLineA();
        if (cmd)
        {
            char buf[512];
            strncpy_1411BD6D0(buf, cmd, 0x1ff);
            buf[0x1ff] = '\0';
            for (char* p = buf; *p; ++p)
                *p = static_cast<char>(tolower_1411BC5AC(*p));
            if (strstr_14119E548(buf, "-randomizememory"))
                g_bRandomizeMemory_167208B0F = 1;
            if (strstr_14119E548(buf, "-noinitmemory"))
                g_bTrackAllocs_14171A08B = 0;
        }
    }

    u8* dst = static_cast<u8*>(ptr);
    if (g_bRandomizeMemory_167208B0F)
    {
        u32 off = g_nRandOffset_14D40B530;
        while (size > 0x100)
        {
            memcpy(dst, g_RandBytes_141313A10 + off, 0x100);
            dst += 0x100;
            size -= 0x100;
        }
        memcpy(dst, g_RandBytes_141313A10 + off, size);
        g_nRandOffset_14D40B530 = IndexOps::ThroughCarry(static_cast<u8>(off + IndexOps::ThroughSimd(static_cast<u32>(size))));
    }
    else if (g_bFillMemory_167208B0E)
    {
        if (size <= 0x24)
        {
            memcpy(dst, &g_FillPattern_1413139C8, size);
            return;
        }
        u8* end = dst + size;
        u8* alignedStart = reinterpret_cast<u8*>((reinterpret_cast<u64>(dst) + 0x1f) & ~0x1full);
        u8* alignedEnd = reinterpret_cast<u8*>(reinterpret_cast<u64>(end) & ~0x1full);
        memcpy(dst, &g_FillPattern_1413139C8, alignedStart - dst);
        const u8* fillPtr = g_FillPatternBytes_1413139CC - (reinterpret_cast<u64>(dst) & 3);
        const u32 pat = *reinterpret_cast<const u32*>(fillPtr);
        __m128i v = _mm_set1_epi32(static_cast<int>(pat));
        for (u8* p = alignedStart; p != alignedEnd; p += 0x20)
        {
            _mm_stream_si128(reinterpret_cast<__m128i*>(p), v);
            _mm_stream_si128(reinterpret_cast<__m128i*>(p + 0x10), v);
        }
        memcpy(alignedEnd, fillPtr, end - alignedEnd);
    }
}
