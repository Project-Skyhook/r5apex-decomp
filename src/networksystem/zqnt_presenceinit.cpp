// Session transport and rich presence initialization.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CommandLine
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual const char *Find(const char *, const char **);
};
using Callback = void (*)();
struct Handlers { Callback handler[6]; };
struct Presence
{
    void *methods;
    void *reserved;
    Callback open, close;
    char application[64];
};
struct Padding { u64 value; };
struct Address { u64 family; Padding padding; };
extern "C"
{
extern CommandLine g_CommandLine_141F07600;
extern bool g_HasCommandLine_167208B0D;
extern void *g_Lock_16710A740;
extern int g_Socket_16710A2A4;
extern const char g_Application_141345320[];
extern byte g_Storage_1428B1B78[], g_Mutex_15FA44C20[], g_Methods_14172E9D0[];
extern void *g_Heap_14B37B748;
extern u32 g_Process_14B3776FC;
extern Handlers g_Pending_14B37B750, g_Active_14B377708;
extern Presence *g_Current_14B377700;
extern Presence g_Presence_15FA65D50;
void Ignore0_1401B3280();
void Ignore1_1401B3280();
void Ignore2_1401B3280();
void Ignore3_1401B3280();
void Ignore4_1401B3280();

void Join_1402DA0C0();
void Open_1401F0A30();
void Close_1401F0A40();
void *Allocate_14117FD24(size_t, void *);
void Register_1401EF590(const wchar_t *, void *);
int Lock_141159080(void *);
int Unlock_1411590E0(void *);
void Report_141158BA8(int);
void Configure_14034D450();
void Start_14034C070();
__declspec(noreturn) void Abort_1411BEAF0();
__declspec(dllimport) void InitializeSRWLock(void **);
__declspec(dllimport) int MultiByteToWideChar(u32, u32, const char *, int, wchar_t *, int);
__declspec(dllimport) u32 GetCurrentProcessId();
__declspec(dllimport) u64 socket(int, int, int);
__declspec(dllimport) int ioctlsocket(u64, int, u32 *);
__declspec(dllimport) int bind(u64, const Address *, int);
}
}

// @decomp va=0x14034d660 symbol=InitializeSession_14034D660 status=cleaned name=InitializeSession subsys=network
extern "C" DECOMP_NOINLINE void InitializeSession_14034D660()
{
    InitializeSRWLock(&g_Lock_16710A740);
    CommandLine *cmd = &g_CommandLine_141F07600;
    if (!g_HasCommandLine_167208B0D)
        cmd = nullptr;
    if (!cmd->Find("-nodiscord", nullptr))
    {
        Handlers handlers = { Ignore0_1401B3280, Ignore1_1401B3280, Ignore2_1401B3280,
                              Ignore3_1401B3280, Ignore4_1401B3280, Join_1402DA0C0 };
        g_Heap_14B37B748 = Allocate_14117FD24(1, g_Storage_1428B1B78);
        if (g_Heap_14B37B748)
        {
            wchar_t app[32];
            MultiByteToWideChar(65001, 0, g_Application_141345320, -1, app, 32);
            Register_1401EF590(app, nullptr);
            g_Process_14B3776FC = GetCurrentProcessId();
            if (int e = Lock_141159080(g_Mutex_15FA44C20))
                Report_141158BA8(e);
            g_Pending_14B37B750 = handlers;
            handlers = {};
            g_Active_14B377708 = handlers;
            if (int e = Unlock_1411590E0(g_Mutex_15FA44C20))
                Report_141158BA8(e);
            if (!g_Current_14B377700)
            {
                Presence &p = g_Presence_15FA65D50;
                p.methods = g_Methods_14172E9D0;
                char *dest = p.application;
                const char *src = g_Application_141345320;
                while (*src && size_t(src - g_Application_141345320) + 1 < 64)
                    *dest++ = *src++;
                unsigned terminator;
                _addcarry_u32(0, 0, 0, &terminator);
                *dest = char(terminator);
                g_Current_14B377700 = &p;
                p.open = Open_1401F0A30;
                p.close = Close_1401F0A40;
            }
        }
    }
    {
        Address address;
        u64 family;
        _addcarry_u64(0, 2, 0, &family);
        u32 nonblocking;
        g_Socket_16710A2A4 = int(socket(int(family), int(family), 0));
        if (g_Socket_16710A2A4 < 0)
            goto fail;
        Configure_14034D450();
        nonblocking = 1;
        if (ioctlsocket(g_Socket_16710A2A4, 0x8004667e, &nonblocking) < 0)
            goto fail;
        address.family = family;
        address.padding = {};
        if (bind(g_Socket_16710A2A4, &address, sizeof(address)) < 0)
            goto fail;
    }
    Start_14034C070();
    return;
fail:
    Abort_1411BEAF0();
}
