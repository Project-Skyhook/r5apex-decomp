// Source Engine networksystem: CClientState::ProcessStringCmd implementation.
#include "tier0/platform.h"
#include <string.h>

struct Command
{
    int source;
    int argc;
    size_t argOffset;
    char command[1024];
    const char* argv[64];
};

struct ClientState
{
    byte pad[0x18344];
    bool restricted;
};

struct StringCommand
{
    byte pad[32];
    const char* text;
};

extern "C" int g_ServerState_16073AE08;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" byte g_CommandLock_15FA75EB8[];
extern "C" byte g_CommandBuffer_15FA82B10[];
extern "C" void InsertText_14046EDF0(void*, const char*, int, int);
extern "C" void AddMarker_14020D470(int, int);
extern "C" void AddText_14020D370(int, const char*, int);
extern "C" bool g_BreakSetInitialized_14D40BB08;
extern "C" byte g_BreakSet_167F4F540[256];
extern "C" bool Tokenize_14046F5F0(Command*, const char*);

// @decomp va=0x14028cb00 symbol=ProcessStringCommand_14028CB00 status=cleaned name=CClientState::ProcessStringCmd subsys=network
extern "C" DECOMP_NOINLINE bool ProcessStringCommand_14028CB00(ClientState* client, StringCommand* message)
{
    if (client->restricted && g_ServerState_16073AE08 < 2)
    {
        if (!g_BreakSetInitialized_14D40BB08)
        {
            g_BreakSetInitialized_14D40BB08 = true;
            memset(g_BreakSet_167F4F540, 0, sizeof(g_BreakSet_167F4F540));
            const char* breaks = "{}()':";
            byte code = '{';
            const char* ch = breaks;
            do
            {
                g_BreakSet_167F4F540[code] = 1;
                code = *++ch;
            } while (code);
        }

        Command args;
        args.argc = 0;
        args.argOffset = 0;
        args.command[0] = 0;
        args.source = -1;
        if (message->text)
        {
            Tokenize_14046F5F0(&args, message->text);
            if (args.argc > 0)
            {
                AddMarker_14020D470(0, 'a');
                AddText_14020D370(0, message->text, 0);
                AddMarker_14020D470(0, 'b');
            }
        }
    }
    else
    {
        const char* text = message->text;
        EnterCriticalSection(g_CommandLock_15FA75EB8);
        InsertText_14046EDF0(g_CommandBuffer_15FA82B10, text, 0, -1);
        LeaveCriticalSection(g_CommandLock_15FA75EB8);
    }
    return true;
}
