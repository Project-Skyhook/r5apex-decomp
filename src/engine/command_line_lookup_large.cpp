#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct CriticalSection;
extern "C" CriticalSection g_CmdLineCS_1641E4400;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);
struct CommandLine
{
    void* vtable;
    char* line;
    byte pad[0x18];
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

namespace
{
extern "C" int FoldCase_1411BC5AC(int);
extern "C" void ParseCommandLine_14045DF30(CommandLine*);

static FORCEINLINE char* FindOptionText(char* line, const char* key, byte first)
{
    if (!line || !key)
        return nullptr;
    for (char* cursor = line; first; first = byte(*++cursor))
    {
        if (FoldCase_1411BC5AC(first) != FoldCase_1411BC5AC(byte(*key)))
            continue;
        const char* a = cursor + 1;
        const char* b = key + 1;
        while (*b)
        {
            if (!*a)
                return nullptr;
            if (FoldCase_1411BC5AC(byte(*a)) != FoldCase_1411BC5AC(byte(*b)))
                break;
            ++a;
            ++b;
        }
        if (!*b)
            return cursor;
    }
    return nullptr;
}
}

// @decomp va=0x14045d850 symbol=CommandLine_RemoveParm status=cleaned name=CCommandLine::RemoveParm subsys=engine_core
extern "C" DECOMP_NOINLINE void CommandLine_RemoveParm(CommandLine* cmdInput, const char* key)
{
    u64 cmdBits;
    _addcarry_u64(0, reinterpret_cast<u64>(cmdInput), 0, &cmdBits);
    CommandLine* cmd = reinterpret_cast<CommandLine*>(cmdBits);
    EnterCriticalSection(&g_CmdLineCS_1641E4400);
    if (cmd->line)
    {
        char* cursor = cmd->line;
        while (byte first = byte(*cursor))
        {
            size_t remaining = strlen(cursor);
            char* match = FindOptionText(cursor, key, first);
            if (!match)
                break;
            char* next = match + 1;
            bool quoted = false;
            if (match > cmd->line && match[-1] == '"')
                quoted = true;
            while (next && *next && *next != ' ' && *next != '"')
                ++next;
            if (next && size_t(next - match) > strlen(key))
            {
                cursor = next;
                continue;
            }
            while (next && *next && *next != '-' && *next != '+')
                ++next;
            if (next && next[-1] == '"')
                --next;
            if (quoted)
                --match;
            if (next && *next)
            {
                ptrdiff_t tail = remaining - (next - cursor);
                memmove(match, next, tail);
                match[tail] = 0;
            }
            else
                memset(match, 0, next - match);
        }
        while (true)
        {
            size_t length = strlen(cmd->line);
            if (!length || cmd->line[length - 1] != ' ')
                break;
            cmd->line[length - 1] = 0;
        }
        ParseCommandLine_14045DF30(cmd);
    }
    LeaveCriticalSection(&g_CmdLineCS_1641E4400);
}
