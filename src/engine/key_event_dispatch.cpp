// @decomp-ltcg
#include <string.h>
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct KeyEvent
{
    const char* cmd;
    int tick;
    bool down;
};

extern "C"
{
    __declspec(dllimport) void EnterCriticalSection(void*);
    __declspec(dllimport) void LeaveCriticalSection(void*);
    int Format_14047CBE0(char*, size_t, const char*, ...);
    void Cbuf_InsertTextLocked(int, const char*, int);
    void Cbuf_AddText(int, const char*, int);
    void QueueCommand_14046EDF0(void*, const char*, int, int);
    extern byte g_CmdLock_15FA75EB8;
    extern byte g_CmdBuf_15FA82B10[];
    extern int g_ConsoleBlock_160677B9C, g_ConsoleBlock_160677B4C, g_ConsoleBlock_160677BEC;
    extern int g_ConsoleBlock_160677BC4, g_ConsoleBlock_160677B74, g_ConsoleBlock_160677C14;
}

}

extern "C" __declspec(dllexport) bool KeyCommandEquals(const char* cmd, const char* expected)
{
    return Compare_140466D30(cmd, expected) == 0;
}

// @decomp va=0x140242570 symbol=Engine_DispatchKeyCmd status=cleaned name=Engine_DispatchKeyCmd subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_DispatchKeyCmd(const KeyEvent* ev)
{
    const char* cmd = ev->cmd;
    int tick = ev->tick;
    if (!cmd || cmd[0] == '\0')
        return false;

    if (!ev->down)
    {
        if (cmd[0] != '+')
            return false;
        char buf[0x400];
        Format_14047CBE0(buf, 0x400, "%s\n", cmd);
        bool atStart = true;
        for (char* p = buf; *p != '\0'; ++p)
        {
            if (atStart)
            {
                if (*p == ' ' || *p == '\t')
                    continue;
                if (*p == '+')
                    *p = '-';
                atStart = false;
            }
            else if (*p == ';')
            {
                atStart = true;
            }
        }
        EnterCriticalSection(&g_CmdLock_15FA75EB8);
        QueueCommand_14046EDF0(g_CmdBuf_15FA82B10, buf, 0, tick);
        LeaveCriticalSection(&g_CmdLock_15FA75EB8);
        return true;
    }

    if (cmd[0] == '+')
    {
        Cbuf_InsertTextLocked(0, cmd, tick);
        return true;
    }

    if (KeyCommandEquals(cmd, "toggleconsole"))
    {
        if (g_ConsoleBlock_160677B9C || g_ConsoleBlock_160677B4C || g_ConsoleBlock_160677BEC ||
            g_ConsoleBlock_160677BC4 || g_ConsoleBlock_160677B74 || g_ConsoleBlock_160677C14)
            return false;
    }

    Cbuf_InsertTextLocked(0, cmd, tick);
    Cbuf_AddText(0, "\n", 0);
    return true;
}
