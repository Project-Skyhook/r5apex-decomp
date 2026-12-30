#include <intrin.h>
#include "tier0/platform.h"

extern "C"
{
    struct CommandLineState
    {
        u8 pad00[0x08];
        const char* m_pCmdLine; // +0x08
        u8 pad10[0x14];
        u8 m_bBusy;             // +0x24
    };
    extern u8 g_CmdLineCS_1641E4400[];                                      // 0x1641e4400
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs); // 0x1412969c0
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs); // 0x1412969b0
    extern void __fastcall ClearArguments_14045E030(CommandLineState* self);  // 0x14045e030
    extern void __fastcall CCommandLine_AddArgument(CommandLineState* self, const char* start, const char* end); // 0x14045de70
}

static __forceinline bool IsWs(u8 c)
{
    return (c >= 9 && c <= 13) || c == ' ';
}

// @decomp va=0x14045df30 symbol=ParseCommandLine_14045DF30 status=cleaned name=CCommandLine::ParseArguments subsys=engine_core
extern "C" DECOMP_NOINLINE void ParseCommandLine_14045DF30(CommandLineState* self)
{
    EnterCriticalSection(g_CmdLineCS_1641E4400);
    self->m_bBusy = 1;
    ClearArguments_14045E030(self);
    const char* p = self->m_pCmdLine;
    if (p)
    {
        while (*p && IsWs((u8)*p))
            ++p;
        _ReadBarrier();
        bool inQuotes = false;
        const char* start = nullptr;
        u8 c;
        while ((c = (u8)*p) != 0)
        {
            if (inQuotes)
            {
                if (c == '"')
                {
                    CCommandLine_AddArgument(self, start, p);
                    start = nullptr;
                    inQuotes = false;
                }
            }
            else if (!start)
            {
                if (c == '"')
                {
                    inQuotes = true;
                    start = p + 1;
                }
                else if (!IsWs(c))
                {
                    start = p;
                }
            }
            else if (IsWs(c))
            {
                CCommandLine_AddArgument(self, start, p);
                start = nullptr;
            }
            ++p;
        }
        if (start)
            CCommandLine_AddArgument(self, start, p);
    }
    self->m_bBusy = 0;
    LeaveCriticalSection(g_CmdLineCS_1641E4400);
}
