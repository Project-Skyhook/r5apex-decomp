#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
extern "C" {
    int __stdio_common_vsprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
    u64* COM_GetPrintMessageBuffer();
    void Error_140464C60(const char*, ...);
    void LaunchVConfig();
}

struct ICommandLine
{
    struct Vtbl
    {
        void* pad0[9];
        const char* (*ParmValue)(ICommandLine*, const char*, const char*); // +0x48
        void* pad1;
        s32 (*FindParm)(ICommandLine*, const char*); // +0x58
    }* vtbl;
};

extern "C" char g_errBuf_167EDD6B0[0x100];
extern "C" u8 g_errTrunc_167EDD7AF;
extern "C" u32 g_platMode_14171BB58;
extern "C" u8 g_cmdLineInit_167208B0D;
extern "C" ICommandLine g_cmdLine_141F07600;

}

// @decomp va=0x140448e50 symbol=Sys_FormatError status=cleaned name=Sys_FormatError subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Sys_FormatError(bool checkVProject, s32 code, const char* fmt, ...)
{
    const char* format = fmt;
    va_list args;
    va_start(args, fmt);
    s32 n = __stdio_common_vsprintf_1411ABF48(*COM_GetPrintMessageBuffer() | 1, g_errBuf_167EDD6B0, 0x100, format, nullptr, args);
    va_end(args);
    n = n < 0 ? -1 : n;
    _ReadBarrier();
    g_errTrunc_167EDD7AF = (u32)n > 0xff ? 0 : g_errTrunc_167EDD7AF;

    if (checkVProject && g_platMode_14171BB58 == 1)
    {
        ICommandLine* cmd = &g_cmdLine_141F07600;
        if (!g_cmdLineInit_167208B0D)
            cmd = nullptr;
        if (!cmd->vtbl->FindParm(cmd, "-NoVConfig"))
        {
            ICommandLine* cmd2 = &g_cmdLine_141F07600;
            if (!g_cmdLineInit_167208B0D)
                cmd2 = nullptr;
            auto getParam = cmd2->vtbl->ParmValue;
            const char* game = getParam(cmd2, "-game", nullptr);
            if (!getParam(cmd2, "-vproject", game))
                LaunchVConfig();
        }
    }
    if (g_platMode_14171BB58 <= 1)
    {
        Error_140464C60("%s\n", g_errBuf_167EDD6B0);
    }
    return code;
}
