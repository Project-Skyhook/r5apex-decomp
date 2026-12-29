#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Var
{
    byte pad[0x58];
    const char* text;
    byte gap[12];
    int value;
};
struct Files
{
    struct Methods
    {
        void* unused;
        int (*Write)(Files*, const char*, int, void*);
        void* (*Open)(Files*, const char*, const char*, const char*, int);
        void (*Close)(Files*, void*);
    } *methods;
};
struct System { void* vptr; Files io; };
struct Time { int sec, min, hour, day, month, year, weekday, yearday, dst; };
extern "C" {
extern Var *g_Flush_141732378, *g_Name_141874B48, *g_Timestamp_1417325F8;
extern unsigned g_Flags_141874B38;
extern bool g_Prefix_14910575A, g_Engine_1606865E5, g_Line_1427D7A44;
extern char g_Text_160686680[], g_Date_1699256C0[128];
extern void *g_Handle_14B37C4E8, *g_Vars_14D40B348;
extern System* g_Files_14171A598;
extern byte g_LogLock_160676D10[], g_TimeLock_1641E49D8[];
__declspec(dllimport) void EnterCriticalSection(void*);
__declspec(dllimport) void LeaveCriticalSection(void*);
s64 Time_1411BBD44(s64*);
Time* LocalTime_1411BDB50(s64*);
int Format_14047CBE0(char*, int, const char*, ...);
const char* Find_14047C870(const char*, const char*);
}
static FORCEINLINE void Write(const char* text, void* file)
{
    Files* fs = &g_Files_14171A598->io;
    fs->methods->Write(fs, text, int(strlen(text)), file);
}
static FORCEINLINE void Close()
{
    Files* fs = &g_Files_14171A598->io;
    fs->methods->Close(fs, g_Handle_14B37C4E8);
}
static FORCEINLINE const char* GetDate()
{
    s64 now;
    Time_1411BBD44(&now);
    s64 saved = now;
    EnterCriticalSection(g_TimeLock_1641E49D8);
    s64 timestamp = saved;
    Time local;
    if (Time* p = LocalTime_1411BDB50(&timestamp))
        local = *p;
    else
        memset(&local, 0, sizeof(local));
    LeaveCriticalSection(g_TimeLock_1641E49D8);
    Format_14047CBE0(g_Date_1699256C0, 128, "%02i/%02i/%04i - %02i:%02i:%02i",
                     local.month + 1, local.day, local.year + 1900, local.hour, local.min, local.sec);
    return g_Date_1699256C0;
}
}

// @decomp va=0x140211360 symbol=ConsoleLog_140211360 status=cleaned name=ConsoleLog_140211360 subsys=engine_core
extern "C" DECOMP_NOINLINE void ConsoleLog_140211360(const char* text)
{
    bool flush = g_Vars_14D40B348 && g_Flush_141732378->value;
    if (flush)
    {
        EnterCriticalSection(g_LogLock_160676D10);
        if (g_Handle_14B37C4E8)
            Close();
        const char* name;
        if (g_Flags_141874B38 & 0x1000)
            name = "FCVAR_NEVER_AS_STRING";
        else
        {
            name = g_Name_141874B48->text ? g_Name_141874B48->text : "";
            if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(name))))
                goto fallback;
        }
        if (s64(strlen(name)) <= 0)
        {
        fallback:
            name = "console.log";
        }
        Files* fs = &g_Files_14171A598->io;
        g_Handle_14B37C4E8 = fs->methods->Open(fs, name, "a", nullptr, 0);
    }
    if (g_Handle_14B37C4E8)
    {
        if (g_Prefix_14910575A)
            Write(!g_Engine_1606865E5 ? g_Text_160686680 : "engine:  ", g_Handle_14B37C4E8);
        void* handle = g_Handle_14B37C4E8;
        if (g_Vars_14D40B348 && g_Timestamp_1417325F8->value)
        {
            if (g_Line_1427D7A44)
            {
                const char* date = GetDate();
                Write(date, g_Handle_14B37C4E8);
                Write(": ", g_Handle_14B37C4E8);
                handle = g_Handle_14B37C4E8;
            }
            g_Line_1427D7A44 = Find_14047C870(text, "\n") != nullptr;
        }
        Write(text, handle);
        if (flush)
        {
            Close();
            g_Handle_14B37C4E8 = nullptr;
        }
    }
    if (flush)
        LeaveCriticalSection(g_LogLock_160676D10);
}

