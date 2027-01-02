#include "tier0/platform.h"
#include <intrin.h>

namespace {
struct ProcessEnvironment
{
    byte reserved[0xbc];
    u32 ntGlobalFlag;
};

extern "C" bool IsPackagedApp_1411D0990();
extern "C" void TryCorExitProcess_1411BF3E4(u32);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void*, u32);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(u32);
}

// @decomp va=0x1411bf398 symbol=ExitOrTerminateProcess_1411BF398 status=cleaned name=exit_or_terminate_process subsys=engine_core
extern "C" __declspec(noreturn) DECOMP_NOINLINE void ExitOrTerminateProcess_1411BF398(u32 exitCode)
{
    if (IsPackagedApp_1411D0990())
    {
        const auto* peb = reinterpret_cast<const ProcessEnvironment*>(__readgsqword(0x60));
        if (!(u8(peb->ntGlobalFlag >> 8) & 1))
            TerminateProcess(GetCurrentProcess(), exitCode);
    }
    TryCorExitProcess_1411BF3E4(exitCode);
    ExitProcess(exitCode);
}
