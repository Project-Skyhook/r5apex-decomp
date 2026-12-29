// Source Engine: Prints formatted diagnostic messages when the console debug ConVar is enabled.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>

struct ConsoleDebugVar
{
    u8 pad[0x6c];
    int enabled;
};
extern "C" ConsoleDebugVar* g_debug_14173D688;
extern "C" bool g_log_14B3800D7;
extern "C" void LogText_1401E0860(const char*, ...);

// @decomp va=0x140295500 symbol=ConsoleDebugPrint_140295500 status=cleaned name=ConsoleDebugPrint subsys=engine_core
extern "C" DECOMP_NOINLINE void ConsoleDebugPrint_140295500(const char* fmt, ...)
{
    char text[1024];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    if (g_debug_14173D688->enabled)
    {
        wchar_t wide[2048];
        MultiByteToWideChar(CP_UTF8, 0, text, -1, wide, 2048);
        wide[2047] = 0;
        OutputDebugStringW(wide);
        Sleep(0);
    }
    if (g_log_14B3800D7)
        LogText_1401E0860("%s", text);
}
