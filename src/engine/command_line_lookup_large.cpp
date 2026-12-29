// Source Engine: Finds a command-line parameter index by case-insensitive name.
#include "tier0/platform.h"

namespace
{
struct CriticalSection;
extern "C" CriticalSection g_CmdLineCS_1641E4400;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);
struct CommandLine
{
    byte pad[0x28];
    int count;
    const char* args[256];
};

static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}

// @decomp va=0x14045e0e0 symbol=FindParm_14045E0E0 status=cleaned name=CCommandLine::vfunc_11 subsys=engine_core
extern "C" DECOMP_NOINLINE int FindParm_14045E0E0(const CommandLine* cmd, const char* name)
{
    EnterCriticalSection(&g_CmdLineCS_1641E4400);
    int i;
    for (i = 1; i < cmd->count; ++i)
    {
        if (!Compare(name, cmd->args[i]))
            goto found;
    }
    i = 0;
found:
    LeaveCriticalSection(&g_CmdLineCS_1641E4400);
    return i;
}
