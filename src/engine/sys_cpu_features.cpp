#include "tier0/platform.h"
#include <intrin.h>

extern "C" {
    char* FormatString_1024_1403F4910(char* buf, const char* fmt, ...);
    const char* Engine_ReturnSelfPtr(void* obj);
    __declspec(dllimport) s32 __stdcall MessageBoxA(void* hwnd, const char* text, const char* caption, u32 type);
    __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(u32 code);
}

static FORCEINLINE void FatalUnsupportedCpu(char* buf, const char* feat)
{
    const char* msg = Engine_ReturnSelfPtr(FormatString_1024_1403F4910(buf, "CPU does not have %s!\n", feat));
    const char* text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(msg))));
    MessageBoxA(nullptr, text, "Unsupported CPU", 0x10);
    ExitProcess((u32)-1);
}

// @decomp va=0x14044d2b0 symbol=Sys_CheckCpuFeatures status=cleaned name=Sys_CheckCpuFeatures subsys=engine_core
extern "C" DECOMP_NOINLINE void Sys_CheckCpuFeatures()
{
    char buf[0x400];
    s32 info[4];
    __cpuid(info, 1);
    if (!(info[2] & 1))
        FatalUnsupportedCpu(buf, "SSE 3");
    if (!(info[2] & (1 << 9)))
        FatalUnsupportedCpu(buf, "SSSE 3 (Supplemental SSE 3 Instructions)");
    if (!(info[2] & (1 << 23)))
        FatalUnsupportedCpu(buf, "POPCNT");
}
