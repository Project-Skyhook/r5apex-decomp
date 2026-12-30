#include "tier1/convar_ref.h"

#include <string.h>
using namespace ConsoleVariable;

namespace
{
struct Client
{
    struct Methods
    {
        void* pad00[4];
        const char* (*GetName)(Client*);
    }* methods;
};
struct CommandLine
{
    struct Methods
    {
        void* pad00[11];
        int (*Find)(CommandLine*, const char*);
    }* methods;
};
extern "C" bool g_SlowConsole_14B37BE4A;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
}

// @decomp va=0x140342540 symbol=UpdateSlowConsole status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void UpdateSlowConsole(Client* client)
{
    ConVarRef ref(client->methods->GetName(client));
    const char* text = ref.variable->text;
    if (text && s64(strlen(text)) > 0)
    {
        g_SlowConsole_14B37BE4A = true;
        return;
    }
    auto cmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    g_SlowConsole_14B37BE4A = cmd->methods->Find(cmd, "-slowconsole") != 0;
}
