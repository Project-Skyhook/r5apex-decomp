// Source Engine: Formats an end-game reason and transitions out of the active session.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>

extern "C" int g_hostState_14182E670;
extern "C" bool g_endingGame_14B37D979;
extern "C" bool g_reportError_162C61208;
extern "C" bool g_abortFrame_14B37CA22;
extern "C" jmp_buf g_endGameJump_14B37C870;
extern "C" jmp_buf g_abortJump_14B37C700;
extern "C" void Print_140210590(int, const char*);
extern "C" void Disconnect_14023CCA0(bool);
extern "C" void Report_140295820(const char*, ...);
extern "C" void Cleanup_1402BF650();

// @decomp va=0x14022f9a0 symbol=Host_EndGame_14022F9A0 status=cleaned name=Host_EndGame subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_EndGame_14022F9A0(bool showMenu, const char* fmt, ...)
{
    char text[1024];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    g_endingGame_14B37D979 = true;
    int state = g_hostState_14182E670;
    g_hostState_14182E670 = -1;
    Print_140210590(1, text);
    Disconnect_14023CCA0(showMenu);
    g_hostState_14182E670 = state;
    if (g_reportError_162C61208)
    {
        Report_140295820("Host_EndGame: %s\n", text);
        return;
    }
    if (state != -1)
    {
        Cleanup_1402BF650();
        longjmp(g_endGameJump_14B37C870, 1);
    }
    g_endingGame_14B37D979 = false;
    if (g_abortFrame_14B37CA22)
        longjmp(g_abortJump_14B37C700, 1);
}
