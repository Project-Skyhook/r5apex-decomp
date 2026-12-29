// @decomp-flags /d2SSAOptimizer-
// Source Engine: Implements the bind_toggle console command argument handler.
#include "tier0/platform.h"

namespace
{
struct Arguments
{
    int source, argc;
    u8 data[0x408];
    const char* argv[64];
};
}
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" u8 g_commandLock_15FA75EB8[];
extern "C" u8 g_commands_15FA82B10[];
extern "C" void AddText_14046EDF0(void*, const char*, int, int);

// @decomp va=0x14020d2d0 symbol=BindToggle_14020D2D0 status=cleaned name=BindToggle subsys=engine_core
extern "C" DECOMP_NOINLINE void BindToggle_14020D2D0(const Arguments* args)
{
    if (args->argc > 2)
    {
        char text[1024];
        const char* var = args->argv[2];
        const char* key = "";
        if (args->argc > 1)
            key = args->argv[1];
        Format_14047CBE0(text, sizeof(text), "bind %s \"incrementvar %s 0 1 1\"\n", key, var);
        EnterCriticalSection(g_commandLock_15FA75EB8);
        EnterCriticalSection(g_commandLock_15FA75EB8);
        AddText_14046EDF0(g_commands_15FA82B10, text, 0, -1);
        LeaveCriticalSection(g_commandLock_15FA75EB8);
        LeaveCriticalSection(g_commandLock_15FA75EB8);
    }
}
