// Source Engine networksystem: Server_ExecCommand implementation.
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

struct CommandBase
{
    virtual ~CommandBase() {}
    virtual bool IsCommand() const = 0;
    virtual bool IsFlagSet(int) const = 0;
};

struct CvarSystem
{
    CommandBase* (**vtable)(CvarSystem*, const char*);
};

extern "C" bool g_BreakSetInitialized_14D40BB08;
extern "C" byte g_BreakSet_167F4F540[256];
extern "C" CvarSystem* g_Cvar_14D40B348;
extern "C" bool Tokenize_14046F5F0(Command*, const char*);
extern "C" void Dispatch_14020EB20(int, Command*, int, int);

// @decomp va=0x140314320 symbol=Server_ExecCommand_140314320 status=cleaned name=Server_ExecCommand subsys=network
extern "C" DECOMP_NOINLINE bool Server_ExecCommand_140314320(void*, const char* text)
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
    args.source = -1;
    args.argc = 0;
    args.argOffset = 0;
    args.command[0] = 0;
    if (!text || !Tokenize_14046F5F0(&args, text) || !args.argc)
        return false;

    CommandBase* command = g_Cvar_14D40B348->vtable[14](g_Cvar_14D40B348, args.argc > 0 ? args.argv[0] : "");
    if (!command)
        return false;
    if (command->IsCommand() && !command->IsFlagSet(4))
        return false;
    if (args.argc)
        Dispatch_14020EB20(1, &args, 2, -1);
    return true;
}
